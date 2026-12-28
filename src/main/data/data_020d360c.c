#include "game/script_commands.h"

extern int data_020d3628;

u32 data_020d360c[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 2, 8, 0, data_020d3628),
    SC_COPY(51, 36),
    SC_MOVE(OPERAND_VALUE, SC_BLOCK, 0, 50, 51, 52),
};
