#include "game/script_commands.h"

extern u32 data_020fc654[];
extern int data_020fc660;
extern u32 data_020fc664[];
extern u32 data_020fc66c[];
extern unsigned char data_020fc678[];
extern u32 data_020fc688[];

u32 data_020fc5e4[28] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x1, 0, data_020fc660),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x200, 0, data_020fc5e4[14]),
    SC_CALL(data_020fc664),
    SC_CALL(data_020fc688),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xfdff),
    SC_CALCULATE(OPERAND_NUMBER, SC_OR, 33, 0x200),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x80, 0, data_020fc5e4[21]),
    SC_CALL(data_020fc66c),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xff7f),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x40, 0, data_020fc654),
    SC_CALL(data_020fc678),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xffbf),
};
