#include "../../game/script_commands.h"

u32 gModelViewModel0Position[13] = {
    SC_SET(38, 26),
    SC_SET(39, 65496),
    SC_SET(40, 168),
    SC_CALCULATE(OPERAND_VALUE, SC_ADD, 38, 35),
    SC_CALCULATE(OPERAND_VALUE, SC_ADD, 39, 36),
    SC_CALCULATE(OPERAND_VALUE, SC_ADD, 40, 37),
    SC_SET_POSITION(OPERAND_VALUE, 38, 39, 40),
    SC_RETURN,
};
