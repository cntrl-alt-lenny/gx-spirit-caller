#include "../../game/script_commands.h"
#include "../../game/script_fragments.h"

u32 gEffectE0007Model3FinishCommands[4] = {
    SC_WAIT(OPERAND_NUMBER, 115),
    SC_UNLOAD_MODEL,
    SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
    SC_STOP,
};
