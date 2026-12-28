#include "../../game/script_commands.h"

extern unsigned char data_020c76f0[];

u32 data_020c76d4[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 2, 0, data_020c76f0),
    SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 30, 0, 0, 0),
    SC_RETURN,
};
