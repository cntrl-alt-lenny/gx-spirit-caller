#include "../../game/script_commands.h"
#include "../../game/script_jumps.h"

extern u32 gStaffRollLogoScrollCommands[];
extern u32 gStaffRollPageLoadCommands[];
extern u32 gStaffRollPageUnloadCommands[];

u32 gStaffRollBackgroundDispatchCommands[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 0, 1, 0, gStaffRollLogoScrollCommands),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 0, 2, 0, gStaffRollBackgroundDispatchCommands[8]),
    SC_CALL(gStaffRollPageLoadCommands),

    /* data_020c794c */
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 0, 4, 0, gStaffRollBackgroundLoopCommands),
    SC_CALL(gStaffRollPageUnloadCommands),
};
