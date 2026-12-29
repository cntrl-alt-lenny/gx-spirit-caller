#include "../../game/script_commands.h"

u32 gStaffRollPairGamePairMarkLoopCommands[] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 1),
    SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
    SC_SHOW_MODEL(OPERAND_NUMBER, 1),
    SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 0, 0),
    SC_WAIT(OPERAND_NUMBER, 40),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, -2),
    SC_JUMP(gStaffRollPairGamePairMarkLoopCommands),
};
