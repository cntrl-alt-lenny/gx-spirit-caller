#include "../../game/script_commands.h"
#include "../../game/script_fragments.h"

u32 gEffectE0012FinishCommands[6] = {
    SC_WAIT(OPERAND_NUMBER, 90),
    SC_UNLOAD_MODEL,
    SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
    SC_STOP,
};
