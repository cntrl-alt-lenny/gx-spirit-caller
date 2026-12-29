#include "../../game/script_commands.h"

extern u32 data_020e6090[];

u32 gDuelEffectSubDetailMoveBack[9] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_EQ, 3, 4),
    SC_MOVE(OPERAND_VALUE, SC_BLOCK, 21, 35, 36, 37),
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_NE, 2, 2),
    SC_JUMP(data_020e6090),
};
