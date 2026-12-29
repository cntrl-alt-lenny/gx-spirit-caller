#include "../../game/script_commands.h"

u32 gDuelEffectsMainVisibilityState20[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 0, 0, gDuelEffectsMainVisibilityState20[9]),
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_EQ, 3, 2),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_NE, 3, 2),
    SC_SHOW_MODEL(OPERAND_NUMBER, 1),

    /* data_020e36dc */
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_NE, 2, 20),
    SC_RETURN,
};
