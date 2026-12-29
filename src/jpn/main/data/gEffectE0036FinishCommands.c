#include "../../game/script_commands.h"
#include "../../game/script_fragments.h"

u32 gEffectE0036FinishCommands[12] = {
    SC_WAIT(OPERAND_NUMBER, 25),
    SC_FADE(OPERAND_NUMBER, SC_BLOCK, 0, 31, 0, 0),
    SC_FADE(OPERAND_NUMBER, SC_BLOCK, 20, 0, 0, 0),
    SC_UNLOAD_MODEL,
    SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
    SC_STOP,
};
