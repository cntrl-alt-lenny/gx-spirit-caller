#include "../../game/script_commands.h"
#include "../../game/script_fragments.h"

u32 gRecipeFrameFadeOut[5] = {
    SC_FADE_BRIGHTNESS_EFFECT(OPERAND_NUMBER, SC_BLOCK, 15, -16, -16, 0),
    SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
    SC_STOP,
};
