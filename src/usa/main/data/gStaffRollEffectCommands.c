#include "../../game/script_commands.h"

u32 gStaffRollEffectCommands[] = {
    SC_FADE_BRIGHTNESS_EFFECT(OPERAND_NUMBER, SC_BLOCK, 0, -16, -16, 0),
    SC_FADE_BRIGHTNESS_EFFECT(OPERAND_NUMBER, SC_BLOCK, 30, 0, 0, 0),
    /* Falls through to gStaffRollEffectDispatchCommands. */
};
