#include "../../game/script_commands.h"
#include "../../game/script_jumps.h"

/* gPackPageFrameModelCommands continues here, then falls through to gPackPageFrameBookLoop. */
u32 gPackPageFrameBookReset[] = {
    SC_SET_POSITION(OPERAND_NUMBER, 0, 4, 0),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 128, 128, 128),
    SC_FLAG5(OPERAND_NUMBER, 0),
    SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 0, 0),
    SC_SET(45, 0),
};
