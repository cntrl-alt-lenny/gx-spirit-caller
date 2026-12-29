#include "../../game/script_commands.h"
#include "../../game/script_fragments.h"

u32 gEffectE1100SplitFlags[11] = {
    SC_COPY(34, 45),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 34, 255),
    SC_CALCULATE(OPERAND_NUMBER, SC_DIVIDE, 45, 256),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 45, 1),
    SC_RETURN,
};
