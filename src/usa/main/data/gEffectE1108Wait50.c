#include "../../game/script_commands.h"
#include "../../game/script_fragments.h"

u32 gEffectE1108Wait50[6] = {
    SC_WAIT(OPERAND_NUMBER, 50),
    SC_UNLOAD_MODEL,
    SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
    SC_STOP,
};
