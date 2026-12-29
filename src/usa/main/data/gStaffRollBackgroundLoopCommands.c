#include "../../game/script_commands.h"
#include "../../game/script_jumps.h"

u32 gStaffRollBackgroundLoopCommands[] = {
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(gStaffRollBackgroundDispatchCommands),
};
