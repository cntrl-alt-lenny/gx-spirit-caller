#include "../../game/script_commands.h"

u32 gModelViewEffect2BlendLoop[10] = {
    SC_BLEND_PLANES(OPERAND_NUMBER, 1, 0, 63),
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 0, 0x2),
    SC_BLEND_PLANES(OPERAND_NUMBER, 1, 4, 63),
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_CLEAR, 0, 0x2),
    SC_JUMP(gModelViewEffect2BlendLoop),
};
