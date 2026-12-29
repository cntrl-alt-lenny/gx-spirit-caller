#include "../../game/script_commands.h"
#include "../../game/script_fragments.h"

u32 gEffectE0014Model6FinishCommands[6] = {
    SC_WAIT(OPERAND_NUMBER, 21),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 6, 128, 0, 128),
    SC_UNLOAD_MODEL,
    SC_STOP,
};
