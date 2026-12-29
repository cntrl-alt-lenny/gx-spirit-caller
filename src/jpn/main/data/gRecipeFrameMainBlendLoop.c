#include "../../game/script_commands.h"

u32 gRecipeFrameMainBlendLoop[12] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 0, 0x10),
    SC_BLEND(OPERAND_NUMBER, SC_BLOCK, 10, 6, 10, 0),
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 0, 0x20),
    SC_BLEND(OPERAND_NUMBER, SC_BLOCK, 10, 0, 16, 0),
    SC_JUMP(gRecipeFrameMainBlendLoop),
};
