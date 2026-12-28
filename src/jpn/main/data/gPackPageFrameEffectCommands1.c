#include "../../game/script_commands.h"
#include "../../game/script_lists.h"

u32 gPackPageFrameEffectCommands1[] = {
    SC_BLEND_PLANES(OPERAND_NUMBER, 0, 1, 2),
    SC_BLEND_TYPE(OPERAND_NUMBER, 0),
    SC_BLEND(OPERAND_NUMBER, SC_BLOCK, 0, 16, 0, 0),
    SC_STOP,
};
