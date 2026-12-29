#include "../../game/script_commands.h"
#include "../../game/script_fragments.h"

u32 gStaffRollPairGamePairMarkSetupCommands[6] = {
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 16, 16, 16),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_ANIMATION_MODES(OPERAND_NUMBER, 2, 0, 0),
};

/* Execution falls through to this loop. */
u32 gStaffRollPairGamePairMarkLoopCommands[14] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 1),
    SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
    SC_SHOW_MODEL(OPERAND_NUMBER, 1),
    SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 0, 0),
    SC_WAIT(OPERAND_NUMBER, 40),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, -2),
    SC_JUMP(gStaffRollPairGamePairMarkLoopCommands),
};
