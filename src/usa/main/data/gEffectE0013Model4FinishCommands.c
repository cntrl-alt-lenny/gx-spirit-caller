#include "../../game/script_commands.h"
#include "../../game/script_fragments.h"

u32 gEffectE0013Model4FinishCommands[18] = {
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 128, 0, 128),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_WAIT(OPERAND_NUMBER, 43),
    SC_SHOW_MODEL(OPERAND_NUMBER, 1),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 6, 128, 128, 128),
    SC_WAIT(OPERAND_NUMBER, 41),
    SC_FADE(OPERAND_NUMBER, SC_BLOCK, 0, 31, 0, 0),
    SC_FADE(OPERAND_NUMBER, SC_BLOCK, 15, 0, 0, 0),
    SC_UNLOAD_MODEL,
    SC_STOP,
};
