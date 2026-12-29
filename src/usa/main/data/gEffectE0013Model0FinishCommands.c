#include "../../game/script_commands.h"
#include "../../game/script_fragments.h"

u32 gEffectE0013Model0FinishCommands[15] = {
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 8, 8, 8),
    SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 0, 0),
    SC_WAIT(OPERAND_NUMBER, 90),
    SC_FADE(OPERAND_NUMBER, SC_BLOCK, 0, 31, 0, 0),
    SC_FADE(OPERAND_NUMBER, SC_BLOCK, 15, 0, 0, 0),
    SC_UNLOAD_MODEL,
    SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
    SC_STOP,
};
