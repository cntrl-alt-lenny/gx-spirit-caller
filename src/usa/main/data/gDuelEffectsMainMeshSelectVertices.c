#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

u32 gDuelEffectsMainMeshSelectVertices[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 32, 4, 0, gDuelEffectsMainMeshSelectVertices[21]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 64, 0, gDuelEffectsMainMeshSelectVertices[10]),
    SC_SET_VERTICES(OPERAND_NUMBER, 7, gDuelEffectsMeshes.entries),
    SC_BILLBOARD(OPERAND_NUMBER, 1),
    SC_RETURN,

    /* data_020e430c */
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 128, 0, gDuelEffectsMainMeshSelectVertices[17]),
    SC_SET_VERTICES(OPERAND_NUMBER, 6, gDuelEffectsMeshes.entries),
    SC_BILLBOARD(OPERAND_NUMBER, 0),
    SC_RETURN,

    /* data_020e4328 */
    SC_SET_VERTICES(OPERAND_NUMBER, 4, gDuelEffectsMeshes.entries),
    SC_BILLBOARD(OPERAND_NUMBER, 0),
    SC_RETURN,

    /* data_020e4338 */
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 64, 0, gDuelEffectsMainMeshSelectVertices[28]),
    SC_SET_VERTICES(OPERAND_NUMBER, 16, gDuelEffectsMeshes.entries),
    SC_BILLBOARD(OPERAND_NUMBER, 1),
    SC_RETURN,

    /* data_020e4354 */
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 32, 0, gDuelEffectsMainMeshSelectVertices[35]),
    SC_SET_VERTICES(OPERAND_NUMBER, 15, gDuelEffectsMeshes.entries),
    SC_BILLBOARD(OPERAND_NUMBER, 0),
    SC_RETURN,

    /* data_020e4370 */
    SC_SET_VERTICES(OPERAND_NUMBER, 14, gDuelEffectsMeshes.entries),
    SC_BILLBOARD(OPERAND_NUMBER, 0),
    SC_RETURN,
};
