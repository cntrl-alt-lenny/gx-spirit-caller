#include "game/script_commands.h"

extern u32 data_020f99f4[];
extern int data_020f9a00;
extern u32 data_020f9a04[];
extern u32 data_020f9a0c[];
extern unsigned char data_020f9a18[];
extern u32 data_020f9a28[];
extern u32 data_020f9a30[];
extern u32 data_020f9a5c[];

u32 data_020f9948[43] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x1, 0, data_020f9a00),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x200, 0, data_020f9948[12]),
    SC_CALL(data_020f9a04),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xfdff),
    SC_CALCULATE(OPERAND_NUMBER, SC_OR, 33, 0x200),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x80, 0, data_020f9948[19]),
    SC_CALL(data_020f9a0c),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xff7f),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x40, 0, data_020f9948[26]),
    SC_CALL(data_020f9a18),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xffbf),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x800, 0, data_020f9948[33]),
    SC_CALL(data_020f9a28),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xf7ff),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 32, 0x8, 0, data_020f9948[38]),
    SC_CALL(data_020f9a30),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x8, 0, data_020f99f4),
    SC_CALL(data_020f9a5c),
};
