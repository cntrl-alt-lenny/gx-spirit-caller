#include "../../game/effect_scripts.h"
#include "../../game/script_commands.h"

u32 gEffectE1125Letter2Commands[] = {
    SC_SET(34, 2),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 2, 0, gEffectE1125LetterCommonCommands),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 5, 0, gEffectE1125LetterCommonCommands),
    SC_JUMP(gEffectE1125LetterStop),
};
