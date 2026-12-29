#include "../../game/script_assets.h"
#include "../../game/script_jumps.h"
#include "../../game/script_commands.h"

u32 gDuelEffectsMainModel61Commands[] = {
    SC_SET(35, -211),
    SC_SET(36, 0),
    SC_SET(37, -113),
    SC_SET(45, 0),
    SC_LOAD_SHARED(OPERAND_NUMBER, 8, gDuelFieldAndCardModels.entries, 57, 57),
    SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 11, 10, 10),
    SC_ID(OPERAND_NUMBER, 2, 0),
    SC_CALL(gDuelEffectsMainModel61To64_Scale),
    SC_JUMP(gDuelEffectsMainModel61Commands),
};
