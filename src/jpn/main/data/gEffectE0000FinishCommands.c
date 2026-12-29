#include "../../game/script_commands.h"
#include "../../game/script_fragments.h"

u32 gEffectE0000FinishCommands[13] = {
    SC_MOVE(OPERAND_VALUE, SC_ASYNC, 30, 35, 36, 37),
    SC_WAIT(OPERAND_NUMBER, 90),
    SC_FADE(OPERAND_NUMBER, SC_BLOCK, 0, 31, 0, 0),
    SC_FADE(OPERAND_NUMBER, SC_BLOCK, 15, 0, 0, 0),
    SC_UNLOAD_MODEL,
    SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
    SC_STOP,
};
