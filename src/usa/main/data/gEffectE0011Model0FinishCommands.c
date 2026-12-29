#include "../../game/script_commands.h"
#include "../../game/script_fragments.h"

u32 gEffectE0011Model0FinishCommands[4] = {
    SC_WAIT(OPERAND_NUMBER, 60),
    SC_UNLOAD_MODEL,
    SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
    SC_STOP,
};
