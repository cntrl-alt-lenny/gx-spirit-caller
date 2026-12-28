#include "game/script_commands.h"

extern u32 data_020fbc48[];
extern int data_020fbc54;
extern u32 data_020fbc58[];
extern u32 data_020fbcd0[];
extern unsigned char data_020fbcdc[];
extern u32 data_020fbcec[];

u32 data_020fbbd4[29] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x1, 0, data_020fbc54),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x100, 0, data_020fbbd4[10]),
    SC_CALL(data_020fbc58),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xfeff),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x80, 0, data_020fbbd4[17]),
    SC_CALL(data_020fbcd0),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xff7f),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x40, 0, data_020fbbd4[24]),
    SC_CALL(data_020fbcdc),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xffbf),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x8, 0, data_020fbc48),
    SC_CALL(data_020fbcec),
};
