#include "../../game/script_tables.h"
#include "../../game/script_commands.h"

u32 gDuelEffectSubDetailMoveBack[9] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_EQ, 3, 4),
    SC_MOVE(OPERAND_VALUE, SC_BLOCK, 21, 35, 36, 37),
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_NE, 2, 2),
    SC_JUMP(gDuelEffectSubDetailUpdateLoop),
};
