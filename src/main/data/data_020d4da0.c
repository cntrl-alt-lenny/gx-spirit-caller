#include "game/script_commands.h"

extern u32 data_020d4e0c[];
extern int data_020d4f58;

u32 data_020d4da0[] = {
    SC_SET(34, 2),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 2, 0, data_020d4e0c),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 5, 0, data_020d4e0c),
    SC_JUMP(data_020d4f58),
};
