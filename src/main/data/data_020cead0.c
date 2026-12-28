#include "game/script_commands.h"

extern int data_020ceaec;

u32 data_020cead0[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 2, 8, 0, data_020ceaec),
    SC_COPY(51, 36),
    SC_MOVE(OPERAND_VALUE, SC_BLOCK, 0, 50, 51, 52),
};
