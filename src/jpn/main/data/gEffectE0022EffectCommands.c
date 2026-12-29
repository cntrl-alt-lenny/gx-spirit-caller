#include "../../game/script_commands.h"
#include "../../game/script_fragments.h"

u32 gEffectE0022EffectCommands[13] = {
    SC_WAIT(OPERAND_NUMBER, 180),
    SC_FADE_BRIGHTNESS_EFFECT(OPERAND_NUMBER, SC_BLOCK, 0, 0, 0, 0),
    SC_FADE_BRIGHTNESS_EFFECT(OPERAND_NUMBER, SC_BLOCK, 30, 16, 0, 0),
    SC_WAIT(OPERAND_NUMBER, 3),
    SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
    SC_STOP,
};
