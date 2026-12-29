#include "../../game/script_commands.h"

/* After SC_OUTSIDE the effect continues at gModelViewEffect3FullWindow. */
u32 gModelViewEffect3Commands[3] = {
    SC_OPEN_WINDOW(OPERAND_NUMBER, 2),
    SC_INSIDE(OPERAND_NUMBER, 31),
    SC_OUTSIDE(OPERAND_NUMBER, 27),
};
