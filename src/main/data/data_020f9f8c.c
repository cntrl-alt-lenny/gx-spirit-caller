#include "game/script_commands.h"

extern int data_020fa000;
extern u32 data_020fa004[];
extern u32 data_020fa00c[];
extern unsigned char data_020fa018[];
extern u32 data_020fa028[];

u32 data_020f9f8c[29] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x1, 0, data_020fa000),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x800, 0, data_020f9f8c[10]),
    SC_CALL(data_020fa004),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xf7ff),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x80, 0, data_020f9f8c[17]),
    SC_CALL(data_020fa00c),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xff7f),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x40, 0, data_020f9f8c[24]),
    SC_CALL(data_020fa018),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xffbf),

    SC_CALL(data_020fa028),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(data_020f9f8c),
};
