/*
 * Курсова робота з дисципліни "Архітектура комп'ютерів": "Проектування комп'ютера".
 * Варіант 1. Автор: Антонишин Р. А., КІ-301, 2026.
 *
 * Асемблер СК-16. Запуск: asm <програма.as> <машинний_код.mc>
 * Два проходи: на першому обчислюються адреси міток, на другому генеруються машинні коди.
 * Вихідний файл містить по одному 16-розрядному слову пам'яті в рядку (десяткове число зі знаком):
 * команда займає два рядки (старше, потім молодше слово), директива .fill - один рядок.
 * Помилки: невизначена або повторна мітка, неправильна мітка, невідома команда, зміщення поза
 * межами 16 біт, неправильний номер регістра, переповнення пам'яті. При помилці повертається 1.
 */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sk16.h"

#define MAXLINE   1000
#define MAXLABELS 256
#define MAXLINES  1000

typedef struct
{
    char label[MAXLINE], opcode[MAXLINE], arg0[MAXLINE], arg1[MAXLINE], arg2[MAXLINE];
    int lineNo;     /* номер рядка у вихідному файлі */
    int address;    /* адреса першої комірки */
} Line;

static Line lines[MAXLINES];
static int numLines = 0;
static char labelNames[MAXLABELS][8];
static int labelAddr[MAXLABELS];
static int numLabels = 0;

static void Error(int lineNo, const char* msg, const char* what)
{
    printf("error (line %d): %s '%s'\n", lineNo, msg, what);
    exit(1);
}

/* Розбір рядка на поля: [мітка] команда [поле0 поле1 поле2] [коментар]. */
static int ReadAndParse(FILE* f, Line* ln, int* lineNo)
{
    char buf[MAXLINE];
    for (;;)
    {
        if (fgets(buf, MAXLINE, f) == NULL)
            return 0;
        ++*lineNo;
        char* p = buf;
        while (*p == ' ' || *p == '\t') ++p;
        if (*p == '\0' || *p == '\n' || *p == '\r' || *p == ';')
            continue;                               /* порожній рядок або коментар */
        ln->label[0] = ln->opcode[0] = ln->arg0[0] = ln->arg1[0] = ln->arg2[0] = '\0';
        p = buf;
        if (!(buf[0] == ' ' || buf[0] == '\t'))     /* мітка починається з першої позиції */
        {
            sscanf(p, "%s", ln->label);
            p += strlen(ln->label);
        }
        sscanf(p, "%s %s %s %s", ln->opcode, ln->arg0, ln->arg1, ln->arg2);
        ln->lineNo = *lineNo;
        return 1;
    }
}

static int IsNumber(const char* s)
{
    if (*s == '-' || *s == '+') ++s;
    if (!*s) return 0;
    for (; *s; ++s)
        if (!isdigit((unsigned char)*s)) return 0;
    return 1;
}

static int FindOpcode(const char* name)
{
    for (int i = 0; i < NUM_OPCODES; ++i)
        if (strcmp(name, OPCODE_NAMES[i]) == 0) return i;
    return -1;
}

static int LabelAddress(const char* name, int lineNo)
{
    for (int i = 0; i < numLabels; ++i)
        if (strcmp(labelNames[i], name) == 0) return labelAddr[i];
    Error(lineNo, "undefined label", name);
    return 0;
}

static int Reg(const char* s, int lineNo)
{
    if (!IsNumber(s)) Error(lineNo, "register number expected, found", s);
    int r = atoi(s);
    if (r < 0 || r >= NUM_REGS) Error(lineNo, "register number must be 0..7, found", s);
    return r;
}

/* Поле зміщення: число або мітка (для beq/jma/jmb - відносна адреса переходу). */
static int Offset(const Line* ln, const char* s, int relative)
{
    long v;
    if (IsNumber(s)) v = atol(s);
    else
    {
        v = LabelAddress(s, ln->lineNo);
        if (relative) v -= ln->address + INSTR_WORDS;
    }
    if (v < -32768 || v > 32767) Error(ln->lineNo, "offset does not fit in 16 bits", s);
    return (int)(v & 0xFFFF);
}

int main(int argc, char* argv[])
{
    if (argc != 3)
    {
        printf("error: usage: %s <assembly-code-file> <machine-code-file>\n", argv[0]);
        exit(1);
    }
    FILE* in = fopen(argv[1], "r");
    if (!in) { printf("error in opening %s\n", argv[1]); exit(1); }

    /* Перший прохід: читання рядків, обчислення адрес, таблиця міток. */
    int lineNo = 0, address = 0;
    while (numLines < MAXLINES && ReadAndParse(in, &lines[numLines], &lineNo))
    {
        Line* ln = &lines[numLines];
        ln->address = address;
        if (ln->label[0])
        {
            size_t len = strlen(ln->label);
            if (len > 6 || !isalpha((unsigned char)ln->label[0])) Error(ln->lineNo, "invalid label", ln->label);
            for (size_t i = 0; i < len; ++i)
                if (!isalnum((unsigned char)ln->label[i])) Error(ln->lineNo, "invalid label", ln->label);
            for (int i = 0; i < numLabels; ++i)
                if (strcmp(labelNames[i], ln->label) == 0) Error(ln->lineNo, "duplicate label", ln->label);
            strcpy(labelNames[numLabels], ln->label);
            labelAddr[numLabels++] = address;
        }
        if (strcmp(ln->opcode, ".fill") == 0) address += 1;
        else if (FindOpcode(ln->opcode) >= 0) address += INSTR_WORDS;
        else Error(ln->lineNo, "unrecognized opcode", ln->opcode);
        if (address > MEM_WORDS) Error(ln->lineNo, "program does not fit in memory (128 words)", ln->opcode);
        ++numLines;
    }
    fclose(in);

    /* Другий прохід: генерація машинних кодів. */
    FILE* out = fopen(argv[2], "w");
    if (!out) { printf("error in opening %s\n", argv[2]); exit(1); }
    for (int i = 0; i < numLines; ++i)
    {
        Line* ln = &lines[i];
        if (strcmp(ln->opcode, ".fill") == 0)
        {
            long v = IsNumber(ln->arg0) ? atol(ln->arg0) : LabelAddress(ln->arg0, ln->lineNo);
            if (v < -32768 || v > 65535) Error(ln->lineNo, ".fill value does not fit in 16 bits", ln->arg0);
            short w = (short)(v & 0xFFFF);
            fprintf(out, "%d\n", w);
            printf("%3d: %04X        %s %s %s\n", ln->address, (unsigned)(v & 0xFFFF), ln->label, ln->opcode, ln->arg0);
            continue;
        }
        int op = FindOpcode(ln->opcode);
        unsigned long code = (unsigned long)op << 27;
        switch (op)
        {
        case OP_ADD: case OP_NAND: case OP_DIV: case OP_IMUL: case OP_AND: case OP_XOR:
        case OP_SHL: case OP_ADC: case OP_SBB:                              /* R-тип */
            code |= (unsigned long)Reg(ln->arg0, ln->lineNo) << 24 | (unsigned long)Reg(ln->arg1, ln->lineNo) << 21 |
                    (unsigned long)Reg(ln->arg2, ln->lineNo);
            break;
        case OP_LW: case OP_SW:                                             /* I-тип, абсолютна адреса */
            code |= (unsigned long)Reg(ln->arg0, ln->lineNo) << 24 | (unsigned long)Reg(ln->arg1, ln->lineNo) << 21 |
                    (unsigned long)Offset(ln, ln->arg2, 0);
            break;
        case OP_BEQ: case OP_JMA: case OP_JMB:                              /* I-тип, відносний перехід */
            code |= (unsigned long)Reg(ln->arg0, ln->lineNo) << 24 | (unsigned long)Reg(ln->arg1, ln->lineNo) << 21 |
                    (unsigned long)Offset(ln, ln->arg2, 1);
            break;
        case OP_JALR: case OP_BT:                                           /* J-тип */
            code |= (unsigned long)Reg(ln->arg0, ln->lineNo) << 24 | (unsigned long)Reg(ln->arg1, ln->lineNo) << 21;
            break;
        case OP_DEC: case OP_PUSH: case OP_POP:                             /* S-тип: один регістр */
            code |= (unsigned long)Reg(ln->arg0, ln->lineNo) << 24;
            break;
        default:                                                            /* O-тип: halt, noop */
            break;
        }
        fprintf(out, "%d\n%d\n", (short)((code >> 16) & 0xFFFF), (short)(code & 0xFFFF));
        printf("%3d: %04lX %04lX   %s %s %s %s %s\n", ln->address, (code >> 16) & 0xFFFF, code & 0xFFFF,
               ln->label, ln->opcode, ln->arg0, ln->arg1, ln->arg2);
    }
    fclose(out);
    return 0;
}
