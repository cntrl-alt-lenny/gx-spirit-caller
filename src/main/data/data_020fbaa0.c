#include "game/script_commands.h"

extern ScriptBackgroundData data_020fa8e0[];
extern int data_020fbad8;

u32 data_020fbaa0[14] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x1),
    SC_BG_LAYER(OPERAND_NUMBER, 4),
    SC_SET(44, 26),
    SC_CALCULATE(OPERAND_VALUE, SC_ADD, 44, 3),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 32, 0x800, 0, data_020fbad8),
    SC_BACKGROUND(OPERAND_VALUE, 44, data_020fa8e0),
    SC_BG_PRIORITY(OPERAND_NUMBER, 3),
    SC_JUMP(data_020fbad8),
};
