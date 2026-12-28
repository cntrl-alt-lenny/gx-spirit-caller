#include "game/script_commands.h"

extern u32 data_020d192c[];
extern int data_020d1a78;

u32 data_020d1878[] = {
    SC_SET(34, 0),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 0, 0, data_020d192c),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 5, 0, data_020d192c),
    SC_JUMP(data_020d1a78),
};
