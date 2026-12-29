#include "game/script_commands.h"

extern u32 gEffectE0025HeadSetupCommands[];
extern int gEffectE0025HeadStopCommands;

u32 gEffectE0025ModelCommands5[] = {
    SC_SET(34, 0),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 0, 0, gEffectE0025HeadSetupCommands),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 5, 0, gEffectE0025HeadSetupCommands),
    SC_JUMP(gEffectE0025HeadStopCommands),
};
