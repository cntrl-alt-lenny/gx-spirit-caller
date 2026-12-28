#include "game/script_commands.h"

extern u32 data_020fe030[];
extern int data_020fe03c;
extern u32 data_020fe040[];
extern u32 data_020fe0b8[];
extern unsigned char data_020fe0c4[];
extern u32 data_020fe0d4[];

u32 data_020fdfbc[29] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x1, 0, data_020fe03c),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x100, 0, data_020fdfbc[10]),
    SC_CALL(data_020fe040),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xfeff),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x80, 0, data_020fdfbc[17]),
    SC_CALL(data_020fe0b8),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xff7f),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x40, 0, data_020fdfbc[24]),
    SC_CALL(data_020fe0c4),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xffbf),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x8, 0, data_020fe030),
    SC_CALL(data_020fe0d4),
};
