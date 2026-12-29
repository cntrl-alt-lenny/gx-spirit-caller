#include "../../game/script_commands.h"

u32 gDuelEffectsMainMeshPosition[] = {
    SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
    SC_RETURN,
    SC_MOVE(OPERAND_VALUE, SC_ASYNC, 8, 35, 36, 37),
    SC_RETURN,
};
