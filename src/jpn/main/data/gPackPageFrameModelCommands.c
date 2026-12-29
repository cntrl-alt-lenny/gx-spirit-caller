#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

u32 gPackPageFrameModelCommands[4] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 0, 0x40),
    SC_LOAD_MODEL(OPERAND_NUMBER, 3, gSharedCardModels.entries),
    /* Falls through to gPackPageFrameBookReset. */
};
