#include "../../game/script_commands.h"
#include "../../game/script_fragments.h"

u32 gEffectE0014Model1RevealCommands[8] = {
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 0, 0),
    SC_WAIT(OPERAND_NUMBER, 30),
    SC_SHOW_MODEL(OPERAND_NUMBER, 1),
    SC_WAIT(OPERAND_NUMBER, 60),
    SC_UNLOAD_MODEL,
    SC_STOP,
};
