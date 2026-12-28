#include "game/script_commands.h"

extern ScriptBackgroundData data_020fa8e0[];

u32 data_020f90c8[6] = {
    SC_CALCULATE(OPERAND_VALUE, SC_ADD, 44, 3),
    SC_BACKGROUND(OPERAND_VALUE, 44, data_020fa8e0),
    SC_BG_PRIORITY(OPERAND_NUMBER, 3),
    SC_RETURN,
};
