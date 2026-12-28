#include "../../game/script_commands.h"

extern u32 data_020fd87c[];
extern u32 data_020fd888[];
extern u32 data_020fd894[];
extern u32 data_020fd8a0[];
extern u32 data_020fd8ac[];

u32 gModelViewModel1Commands[15] = {
    SC_SET(47, 4),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 4, 2, 0, data_020fd87c),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 4, 3, 0, data_020fd888),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 4, 4, 0, data_020fd894),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 4, 5, 0, data_020fd8a0),
    SC_JUMP(data_020fd8ac),
};
