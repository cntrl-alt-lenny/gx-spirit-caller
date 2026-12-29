#include "../../game/script_commands.h"
#include "../../game/script_fragments.h"

u32 gEffectE0025OscillationDecayCommands[10] = {
    SC_COPY(48, 49),
    SC_CALCULATE(OPERAND_NUMBER, SC_MULTIPLY, 48, -1),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 48, 600),
    SC_CALCULATE(OPERAND_VALUE, SC_MULTIPLY, 24, 48),
    SC_CALCULATE(OPERAND_NUMBER, SC_DIVIDE, 24, 600),
    SC_RETURN,
};
