#include "../../game/script_commands.h"
#include "../../game/script_lists.h"

u32 gModelViewEffect2Commands[] = {
    SC_BLEND_PLANES(OPERAND_NUMBER, 1, 0, 63),
    SC_BLEND_TYPE(OPERAND_NUMBER, 0),
    SC_BLEND(OPERAND_NUMBER, SC_BLOCK, 0, 11, 5, 0),
};
