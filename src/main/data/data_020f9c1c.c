#include "game/script_commands.h"

extern int data_020f9c90;
extern u32 data_020f9c94[];
extern u32 data_020f9d0c[];
extern unsigned char data_020f9d18[];
extern u32 data_020f9d28[];

u32 data_020f9c1c[29] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x1, 0, data_020f9c90),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x100, 0, data_020f9c1c[10]),
    SC_CALL(data_020f9c94),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xfeff),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x80, 0, data_020f9c1c[17]),
    SC_CALL(data_020f9d0c),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xff7f),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x40, 0, data_020f9c1c[24]),
    SC_CALL(data_020f9d18),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xffbf),

    SC_CALL(data_020f9d28),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(data_020f9c1c),
};
