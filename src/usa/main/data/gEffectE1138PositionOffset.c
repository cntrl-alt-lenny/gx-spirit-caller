#include "../../game/script_commands.h"

u32 gEffectE1138PositionOffset[] = {
    SC_COPY(38, 35),
    SC_COPY(39, 36),
    SC_COPY(40, 37),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 39, 4),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 40, 4),
    SC_RETURN,
    0,
};
