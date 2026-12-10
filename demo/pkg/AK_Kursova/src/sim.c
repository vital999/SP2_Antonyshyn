/*
 * Курсова робота з дисципліни "Архітектура комп'ютерів": "Проектування комп'ютера".
 * Варіант 1. Автор: Антонишин Р. А., КІ-301, 2026.
 *
 * Поведінковий симулятор СК-16. Запуск: sim <машинний_код.mc> > output
 * Перед виконанням кожної команди і один раз перед завершенням виводиться стан машини:
 * лічильник команд, комірки пам'яті з файлу машинних кодів, регістри, прапорець CF і стек.
 * Виконання триває до команди halt; помилки виконання (вихід за межі пам'яті, ділення на 0,
 * переповнення або спустошення стеку, понад 100000 команд) зупиняють симулятор з кодом 1.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sk16.h"

#define MAX_INSTRUCTIONS 100000L

typedef struct
{
    int pc;
    unsigned short mem[MEM_WORDS];
    unsigned short reg[NUM_REGS];
    int cf;                             /* прапорець переносу */
    unsigned short stack[STACK_DEPTH];
    int sp;                             /* кількість слів у стеку */
    int numMemory;                      /* кількість комірок, заданих у файлі */
} State;

static void PrintState(const State* s)
{
    printf("\n@@@\nstate:\n\tpc %d\n\tmemory:\n", s->pc);
    for (int i = 0; i < s->numMemory; ++i)
        printf("\t\tmem[ %d ] %d\n", i, (short)s->mem[i]);
    printf("\tregisters:\n");
    for (int i = 0; i < NUM_REGS; ++i)
        printf("\t\treg[ %d ] %d\n", i, (short)s->reg[i]);
    printf("\tCF %d\n\tstack (%d):", s->cf, s->sp);
    for (int i = 0; i < s->sp; ++i)
        printf(" %d", (short)s->stack[i]);
    printf("\nend state\n");
}

static void Fail(const State* s, const char* msg)
{
    printf("runtime error at pc %d: %s\n", s->pc, msg);
    PrintState(s);
    exit(1);
}

static int ConvertNum(int num)          /* 16-розрядне зміщення в ціле зі знаком */
{
    if (num & (1 << 15)) num -= (1 << 16);
    return num;
}

static int Address(const State* s, int addr)
{
    if (addr < 0 || addr >= MEM_WORDS) Fail(s, "memory address out of range");
    return addr;
}

int main(int argc, char* argv[])
{
    if (argc != 2)
    {
        printf("error: usage: %s <machine-code-file>\n", argv[0]);
        exit(1);
    }
    FILE* f = fopen(argv[1], "r");
    if (!f) { printf("error: can't open file %s\n", argv[1]); exit(1); }

    static State s;
    memset(&s, 0, sizeof s);
    char line[1000];
    while (fgets(line, sizeof line, f))
    {
        int v;
        if (sscanf(line, "%d", &v) != 1) continue;
        if (s.numMemory >= MEM_WORDS) { printf("error: program exceeds memory\n"); exit(1); }
        s.mem[s.numMemory] = (unsigned short)(v & 0xFFFF);
        printf("memory[%d]=%d\n", s.numMemory, v);
        ++s.numMemory;
    }
    fclose(f);

    long count = 0;
    for (;;)
    {
        PrintState(&s);
        if (count >= MAX_INSTRUCTIONS) Fail(&s, "too many instructions (infinite loop?)");
        if (s.pc < 0 || s.pc + 1 >= MEM_WORDS) Fail(&s, "pc out of memory");

        /* Вибірка команди: два звернення до пам'яті (старше і молодше слово). */
        unsigned long code = (unsigned long)s.mem[s.pc] << 16 | s.mem[s.pc + 1];
        int op = (int)(code >> 27) & 0x1F;
        int a = (int)(code >> 24) & 7, b = (int)(code >> 21) & 7, dest = (int)code & 7;
        int off = ConvertNum((int)(code & 0xFFFF));
        unsigned ra = s.reg[a], rb = s.reg[b];
        int next = s.pc + INSTR_WORDS;
        ++count;

        switch (op)
        {
        case OP_ADD:  { unsigned r = ra + rb; s.cf = r > 0xFFFF; s.reg[dest] = (unsigned short)r; break; }
        case OP_NAND: s.reg[dest] = (unsigned short)~(ra & rb); break;
        case OP_LW:   s.reg[b] = s.mem[Address(&s, (short)ra + off)]; break;
        case OP_SW:   s.mem[Address(&s, (short)ra + off)] = (unsigned short)rb; break;
        case OP_BEQ:  if (ra == rb) next = s.pc + INSTR_WORDS + off; break;
        case OP_JALR: s.reg[b] = (unsigned short)(s.pc + INSTR_WORDS); next = (short)ra; break;
        case OP_HALT:
            s.pc = next;
            printf("machine halted\ntotal of %ld instructions executed\nfinal state of machine:\n", count);
            PrintState(&s);
            return 0;
        case OP_NOOP: break;
        case OP_DEC:  s.reg[a] = (unsigned short)(ra - 1); break;
        case OP_DIV:
            if (rb == 0) Fail(&s, "division by zero");
            s.reg[dest] = (unsigned short)(ra / rb);
            break;
        case OP_IMUL: s.reg[dest] = (unsigned short)((short)ra * (short)rb); break;
        case OP_AND:  s.reg[dest] = (unsigned short)(ra & rb); break;
        case OP_XOR:  s.reg[dest] = (unsigned short)(ra ^ rb); break;
        case OP_SHL:  s.reg[dest] = (unsigned short)(rb >= 16 ? 0 : ra << rb); break;
        case OP_JMA:  if (ra > rb) next = s.pc + INSTR_WORDS + off; break;
        case OP_JMB:  if (ra < rb) next = s.pc + INSTR_WORDS + off; break;
        case OP_ADC:  { unsigned r = ra + rb + (unsigned)s.cf; s.cf = r > 0xFFFF; s.reg[dest] = (unsigned short)r; break; }
        case OP_SBB:
        {
            unsigned sub = rb + (unsigned)s.cf;
            s.reg[dest] = (unsigned short)(ra - sub);
            s.cf = ra < sub;
            break;
        }
        case OP_BT:   s.cf = rb >= 16 ? 0 : (int)((ra >> rb) & 1); break;
        case OP_PUSH:
            if (s.sp >= STACK_DEPTH) Fail(&s, "stack overflow");
            s.stack[s.sp++] = (unsigned short)ra;
            break;
        case OP_POP:
            if (s.sp == 0) Fail(&s, "stack underflow");
            s.reg[a] = s.stack[--s.sp];
            break;
        default:
            Fail(&s, "unknown opcode");
        }
        s.pc = next;
    }
}
