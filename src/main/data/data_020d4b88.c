#include "game/script_commands.h"

extern u32 data_020d4c18[];
extern int data_020d4d54;

u32 data_020d4b88[] = {
    SC_SET(34, 1),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 1, 0, data_020d4c18),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 5, 0, data_020d4c18),
    SC_JUMP(data_020d4d54),
};
