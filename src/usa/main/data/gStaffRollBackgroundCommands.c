#include "../../game/script_commands.h"

u32 gStaffRollBackgroundCommands[] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 1),
    /* Falls through to gStaffRollBackgroundDispatchCommands. */
};
