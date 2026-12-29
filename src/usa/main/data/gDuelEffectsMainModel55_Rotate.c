#include "../../game/script_commands.h"
#include "../../game/script_fragments.h"

u32 gDuelEffectsMainModel55_Rotate[7] = {
    SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 0, 0),
    SC_ROTATE(OPERAND_NUMBER, SC_ASYNC, 1200, 0, -256, 0),
    SC_SET(49, 1200),
};
