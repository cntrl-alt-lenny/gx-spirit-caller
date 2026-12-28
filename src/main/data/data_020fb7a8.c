#include "game/script_commands.h"

extern u32 data_020fb808[];
extern int data_020fb814;
extern u32 data_020fb818[];
extern u32 data_020fb820[];
extern unsigned char data_020fb82c[];

u32 data_020fb7a8[24] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x1, 0, data_020fb814),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x800, 0, data_020fb7a8[10]),
    SC_CALL(data_020fb818),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xf7ff),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x80, 0, data_020fb7a8[17]),
    SC_CALL(data_020fb820),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xff7f),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x40, 0, data_020fb808),
    SC_CALL(data_020fb82c),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xffbf),
};
