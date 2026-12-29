#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

u32 gDuelEffectsMainMeshVerticesByZ[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_GT, 37, 0, 0, gDuelEffectsMainMeshVerticesByZ[6]),
    SC_SET_VERTICES(OPERAND_NUMBER, 2, gDuelEffectsMeshes.entries),
    SC_RETURN,

    /* data_020e4398 */
    SC_SET_VERTICES(OPERAND_NUMBER, 1, gDuelEffectsMeshes.entries),
    SC_RETURN,
};
