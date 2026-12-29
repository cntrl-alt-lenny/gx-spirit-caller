#include "../../game/script_commands.h"

u32 gStaffRollPairGameExitCommands[] = {
    SC_COPY(48, 44),
    SC_CALCULATE(OPERAND_NUMBER, SC_MULTIPLY, 48, -1),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 48, 30),
    SC_WAIT(OPERAND_VALUE, 48),
    SC_MOVE(OPERAND_NUMBER, SC_BLOCK, 30, 0, -128, 128),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_RETURN,
};
