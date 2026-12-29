#include "../../game/script_commands.h"
#include "../../game/script_fragments.h"

u32 gEffectE0013Model2FinishCommands[15] = {
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 128, 128, 128),
    SC_FADE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 0, 0),
    SC_FADE(OPERAND_NUMBER, SC_BLOCK, 6, 31, 0, 0),
    SC_WAIT(OPERAND_NUMBER, 34),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 6, 128, 0, 128),
    SC_UNLOAD_MODEL,
    SC_STOP,
};
