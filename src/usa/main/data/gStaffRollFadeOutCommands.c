#include "../../game/script_commands.h"

u32 gStaffRollFadeOutCommands[] = {
    SC_BLEND_PLANES(OPERAND_NUMBER, 1, 4, 0),
    SC_BLEND_TYPE(OPERAND_NUMBER, 1),
    SC_BLEND(OPERAND_NUMBER, SC_BLOCK, 0, 0, 0, 0),
    SC_BLEND(OPERAND_NUMBER, SC_ASYNC, 57, 0, 0, -16),
    SC_RETURN,
};
