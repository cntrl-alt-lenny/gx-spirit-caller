#include "../../game/script_commands.h"
#include "../../game/script_fragments.h"

u32 gEffectE0014Model0FinishCommands[6] = {
    SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 0, 60),
    SC_WAIT(OPERAND_NUMBER, 90),
    SC_UNLOAD_MODEL,
    SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
    SC_STOP,
};
