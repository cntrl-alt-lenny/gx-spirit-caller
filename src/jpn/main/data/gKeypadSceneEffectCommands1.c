#include "../../game/script_commands.h"
#include "../../game/script_lists.h"

u32 gKeypadSceneEffectCommands1[] = {
    SC_BLEND_PLANES(OPERAND_NUMBER, 0, 0, 56),
    SC_BLEND_TYPE(OPERAND_NUMBER, 0),
    SC_BLEND(OPERAND_NUMBER, SC_BLOCK, 0, 16, 0, 0),
    SC_STOP,
    0, 0, /* Unexplained words after STOP. */
};
