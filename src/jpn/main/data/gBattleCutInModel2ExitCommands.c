#include "../../game/script_commands.h"

extern int gBattleCutInModel2StopCommands;

u32 gBattleCutInModel2ExitCommands[] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_EQ, 3, 4),
    SC_MOVE(OPERAND_VALUE, SC_ASYNC, 21, 50, 51, 52),
    SC_WAIT(OPERAND_NUMBER, 21),
    SC_UNLOAD_MODEL,
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_NE, 2, 2),
    SC_JUMP(gBattleCutInModel2StopCommands),
};
