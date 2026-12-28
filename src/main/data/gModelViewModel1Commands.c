#include "game/script_commands.h"

extern u32 data_020fd95c[];
extern u32 data_020fd968[];
extern u32 data_020fd974[];
extern u32 data_020fd980[];
extern u32 data_020fd98c[];

u32 gModelViewModel1Commands[15] = {
    SC_SET(47, 4),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 4, 2, 0, data_020fd95c),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 4, 3, 0, data_020fd968),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 4, 4, 0, data_020fd974),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 4, 5, 0, data_020fd980),
    SC_JUMP(data_020fd98c),
};
