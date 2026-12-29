#include "../../game/script_commands.h"
#include "../../game/script_fragments.h"

u32 gEffectE1138FadeOut[11] = {
    SC_WAIT(OPERAND_NUMBER, 80),
    SC_FADE(OPERAND_NUMBER, SC_BLOCK, 0, 31, 0, 0),
    SC_FADE(OPERAND_NUMBER, SC_ASYNC, 10, 0, 0, 0),
    SC_WAIT(OPERAND_NUMBER, 10),
    SC_UNLOAD_MODEL,
    SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
    SC_STOP,
};
