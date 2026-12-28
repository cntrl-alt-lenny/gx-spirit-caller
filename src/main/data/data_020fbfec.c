#include "game/script_commands.h"

extern u32 data_020fc060[];
extern int data_020fc06c;
extern u32 data_020fc070[];
extern u32 data_020fc0e8[];
extern unsigned char data_020fc0f4[];
extern u32 data_020fc104[];

u32 data_020fbfec[29] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x1, 0, data_020fc06c),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x100, 0, data_020fbfec[10]),
    SC_CALL(data_020fc070),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xfeff),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x80, 0, data_020fbfec[17]),
    SC_CALL(data_020fc0e8),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xff7f),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x40, 0, data_020fbfec[24]),
    SC_CALL(data_020fc0f4),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xffbf),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x8, 0, data_020fc060),
    SC_CALL(data_020fc104),
};
