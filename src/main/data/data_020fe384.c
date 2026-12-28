#include "game/script_commands.h"

extern u32 data_020fe3f8[];
extern int data_020fe404;
extern u32 data_020fe408[];
extern u32 data_020fe410[];
extern unsigned char data_020fe41c[];
extern u32 data_020fe42c[];

u32 data_020fe384[29] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x1, 0, data_020fe404),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x800, 0, data_020fe384[10]),
    SC_CALL(data_020fe408),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xf7ff),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x80, 0, data_020fe384[17]),
    SC_CALL(data_020fe410),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xff7f),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x40, 0, data_020fe384[24]),
    SC_CALL(data_020fe41c),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xffbf),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 32, 0x8, 0, data_020fe3f8),
    SC_CALL(data_020fe42c),
};
