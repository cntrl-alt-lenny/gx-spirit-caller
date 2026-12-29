#include "../../game/script_commands.h"
#include "../../game/script_fragments.h"

u32 gEffectE0014Model8RevealCommands[12] = {
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 128, 0, 128),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_WAIT(OPERAND_NUMBER, 24),
    SC_SHOW_MODEL(OPERAND_NUMBER, 1),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 6, 128, 128, 128),
    SC_WAIT(OPERAND_NUMBER, 54),
    SC_UNLOAD_MODEL,
    SC_STOP,
};
