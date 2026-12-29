#include "game/script_commands.h"

extern u32 gEffectE0025HeadSetupCommands[];
extern int gEffectE0025HeadStopCommands;

u32 gEffectE0025ModelCommands7[] = {
    SC_SET(34, 2),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 2, 0, gEffectE0025HeadSetupCommands),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 5, 0, gEffectE0025HeadSetupCommands),
    SC_JUMP(gEffectE0025HeadStopCommands),
};
