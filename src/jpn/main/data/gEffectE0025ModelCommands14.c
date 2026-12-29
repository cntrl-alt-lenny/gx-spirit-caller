#include "../../game/effect_scripts.h"
#include "../../game/script_commands.h"

u32 gEffectE0025ModelCommands14[] = {
    SC_SET(34, 4),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 4, 0, gEffectE0025LetterSetupCommands),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 5, 0, gEffectE0025LetterSetupCommands),
    SC_JUMP(gEffectE0025LetterStopCommands),
};
