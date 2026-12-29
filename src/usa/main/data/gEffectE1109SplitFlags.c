#include "../../game/script_commands.h"
#include "../../game/script_fragments.h"

u32 gEffectE1109SplitFlags[10] = {
    SC_COPY(34, 45),
    SC_CALCULATE(OPERAND_NUMBER, SC_DIVIDE, 34, 256),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 34, 1),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 45, 255),
    SC_RETURN,
};
