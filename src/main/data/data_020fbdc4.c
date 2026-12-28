#include "game/script_commands.h"

extern u32 data_020fbe24[];
extern int data_020fbe30;
extern u32 data_020fbe34[];
extern u32 data_020fbe3c[];
extern unsigned char data_020fbe48[];

u32 data_020fbdc4[24] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x1, 0, data_020fbe30),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x800, 0, data_020fbdc4[10]),
    SC_CALL(data_020fbe34),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xf7ff),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x80, 0, data_020fbdc4[17]),
    SC_CALL(data_020fbe3c),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xff7f),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x40, 0, data_020fbe24),
    SC_CALL(data_020fbe48),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xffbf),
};
