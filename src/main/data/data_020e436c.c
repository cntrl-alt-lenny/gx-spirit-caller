#include "game/script_commands.h"

extern unsigned char data_020e43b4[];

u32 data_020e436c[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 16, 0, data_020e436c[7]),
    SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 64, 0),
    SC_RETURN,

    /* data_020e4388 */
    SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 0, 0),
    SC_RETURN,
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 16, 0, data_020e43b4),
    SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 12, 0, 64, 0),
    SC_RETURN,
};
