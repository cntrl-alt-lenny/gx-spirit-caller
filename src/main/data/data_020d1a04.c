#include "game/script_commands.h"

extern int data_020d1a74;
extern u32 data_020d1ae8[];
extern u32 data_020d1b98[];

u32 data_020d1a04[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, data_020d1a04[10]),
    SC_CALL(data_020d1ae8),
    SC_CALL(data_020d1b98),
    SC_SET_POSITION(OPERAND_VALUE, 38, 39, 40),

    /* data_020d1a2c */
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 49, 1),
    SC_JUMP_IF(OPERAND_VALUE, SC_GE, 49, 44, 0, data_020d1a74),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 49, 180, 0, data_020d1a04[24]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 49, 240, 0, data_020d1a04[24]),
    SC_JUMP(data_020d1a04),

    /* data_020d1a64 */
    SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 120, 0),
    SC_JUMP(data_020d1a04),
};
