#include "../../game/effect_scripts.h"
#include "../../game/script_commands.h"

u32 gEffectE1125Head4Commands[] = {
    SC_SET(34, 4),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 4, 0, gEffectE1125HeadCommonCommands),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 5, 0, gEffectE1125HeadCommonCommands),
    SC_JUMP(gEffectE1125HeadStop),
};
