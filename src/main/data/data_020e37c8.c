#include "game/script_commands.h"

extern unsigned char data_020e37e8[];

u32 data_020e37c8[] = {
    SC_SCALE(OPERAND_VALUE, SC_BLOCK, 0, 50, 51, 52),
    SC_JUMP_IF(OPERAND_NUMBER, SC_LE, 48, 1, 0, data_020e37e8),
    SC_SHOW_MODEL(OPERAND_NUMBER, 1),
    SC_RETURN,
};
