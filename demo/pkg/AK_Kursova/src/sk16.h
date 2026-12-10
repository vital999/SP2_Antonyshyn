/*
 * Курсова робота з дисципліни "Архітектура комп'ютерів": "Проектування комп'ютера".
 * Варіант 1. Автор: Антонишин Р. А., КІ-301, 2026.
 *
 * Спільні визначення архітектури СК-16 (модифікований спрощений комп'ютер):
 *   - розрядність шини даних і регістрів - 16 біт;
 *   - пам'ять - 256 байт = 128 комірок по 16 біт, адреса комірки - 7 біт;
 *   - регістровий файл - 8 регістрів r0..r7 (r0 завжди 0 за домовленістю);
 *   - команда займає 32 біти = 2 комірки пам'яті (старше слово за меншою адресою);
 *   - прапорець переносу CF;
 *   - апаратний стек глибиною 32 слова (безадресні команди push / pop).
 *
 * Формати команд (біти 31..0):
 *   R:  [31:27] КОП | [26:24] regA | [23:21] regB | [20:3] 0          | [2:0] destReg
 *   I:  [31:27] КОП | [26:24] regA | [23:21] regB | [20:16] 0         | [15:0] зміщення
 *   J:  [31:27] КОП | [26:24] regA | [23:21] regB | [20:0] 0
 *   S:  [31:27] КОП | [26:24] regA | [23:0] 0                          (push, pop, dec)
 *   O:  [31:27] КОП | [26:0] 0                                         (halt, noop)
 */
#ifndef SK16_H
#define SK16_H

#define NUM_REGS     8
#define MEM_WORDS    128        /* 256 байт */
#define STACK_DEPTH  32
#define INSTR_WORDS  2          /* команда займає 2 комірки */

enum Opcode
{
    OP_ADD = 0, OP_NAND, OP_LW, OP_SW, OP_BEQ, OP_JALR, OP_HALT, OP_NOOP,   /* базові команди СК */
    OP_DEC,     /* DEC  regA           : regA = regA - 1                     */
    OP_DIV,     /* DIV  regA regB dest : dest = regA / regB (беззнакове)     */
    OP_IMUL,    /* IMUL regA regB dest : dest = regA * regB (знакове)        */
    OP_AND,     /* AND  regA regB dest : dest = regA & regB                  */
    OP_XOR,     /* XOR  regA regB dest : dest = regA ^ regB                  */
    OP_SHL,     /* SHL  regA regB dest : dest = regA << regB                 */
    OP_JMA,     /* JMA  regA regB off  : if (regA > regB) беззнакове, перехід */
    OP_JMB,     /* JMB  regA regB off  : if (regA < regB) беззнакове, перехід */
    OP_ADC,     /* ADC  regA regB dest : dest = regA + regB + CF, CF = перенос */
    OP_SBB,     /* SBB  regA regB dest : dest = regA - regB - CF, CF = позика  */
    OP_BT,      /* BT   regA regB      : CF = біт regA з номером regB        */
    OP_PUSH,    /* PUSH regA           : стек <- regA                        */
    OP_POP,     /* POP  regA           : regA <- стек                        */
    NUM_OPCODES
};

static const char* const OPCODE_NAMES[NUM_OPCODES] = {
    "add", "nand", "lw", "sw", "beq", "jalr", "halt", "noop",
    "dec", "div", "imul", "and", "xor", "shl", "jma", "jmb",
    "adc", "sbb", "bt", "push", "pop"
};

#endif
