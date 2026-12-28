#include "../../game/script_commands.h"
#include "../../game/script_lists.h"

u32 gStaffRollPairGameEffectCommands[] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 0, 1),
    SC_BLEND_PLANES(OPERAND_NUMBER, 0, 1, 0),
    SC_BLEND_TYPE(OPERAND_NUMBER, 1),
    SC_BLEND(OPERAND_NUMBER, SC_BLOCK, 0, 0, 0, 0),
    SC_BLEND(OPERAND_NUMBER, SC_BLOCK, 60, 0, 0, -8),
    SC_STOP,
};
