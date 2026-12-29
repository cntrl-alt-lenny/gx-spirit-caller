#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

u32 gEffectE0002MeshTextureSelectCommands[] = {
    SC_COPY(48, 35),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 0, 0, gEffectE0002MeshTextureSelectCommands[7]),
    SC_SET(34, 56),
    SC_JUMP(gEffectE0002MeshTextureSelectCommands[14]),

    /* data_020cea3c */
    SC_SET(34, 57),
    SC_CALCULATE(OPERAND_NUMBER, SC_MULTIPLY, 48, -1),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 48, 360),
    SC_JUMP(gEffectE0002MeshTextureSelectCommands[14]),

    /* data_020cea58 */
    SC_CALCULATE(OPERAND_NUMBER, SC_DIVIDE, 48, 72),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 48, 2),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 0, 0, gEffectE0002MeshTextureSelectCommands[50]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 1, 0, gEffectE0002MeshTextureSelectCommands[56]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 2, 0, gEffectE0002MeshTextureSelectCommands[62]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 3, 0, gEffectE0002MeshTextureSelectCommands[68]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 4, 0, gEffectE0002MeshTextureSelectCommands[74]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 5, 0, gEffectE0002MeshTextureSelectCommands[80]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 6, 0, gEffectE0002MeshTextureSelectCommands[86]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 7, 0, gEffectE0002MeshTextureSelectCommands[92]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 8, 0, gEffectE0002MeshTextureSelectCommands[98]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 9, 0, gEffectE0002MeshTextureSelectCommands[104]),
    SC_JUMP(gEffectE0002MeshTextureSelectCommands[50]),

    /* data_020ceae8 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, gDuelEffectsMeshes.entries, 0x2e000, 0x0),
    SC_JUMP(gEffectE0002MeshTextureSelectCommands[110]),

    /* data_020ceb00 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, gDuelEffectsMeshes.entries, 0x2e400, 0x0),
    SC_JUMP(gEffectE0002MeshTextureSelectCommands[110]),

    /* data_020ceb18 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, gDuelEffectsMeshes.entries, 0x2e800, 0x0),
    SC_JUMP(gEffectE0002MeshTextureSelectCommands[110]),

    /* data_020ceb30 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, gDuelEffectsMeshes.entries, 0x2ec00, 0x0),
    SC_JUMP(gEffectE0002MeshTextureSelectCommands[110]),

    /* data_020ceb48 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, gDuelEffectsMeshes.entries, 0x2f000, 0x0),
    SC_JUMP(gEffectE0002MeshTextureSelectCommands[110]),

    /* data_020ceb60 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, gDuelEffectsMeshes.entries, 0x31c00, 0x0),
    SC_JUMP(gEffectE0002MeshTextureSelectCommands[110]),

    /* data_020ceb78 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, gDuelEffectsMeshes.entries, 0x32000, 0x0),
    SC_JUMP(gEffectE0002MeshTextureSelectCommands[110]),

    /* data_020ceb90 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, gDuelEffectsMeshes.entries, 0x32400, 0x0),
    SC_JUMP(gEffectE0002MeshTextureSelectCommands[110]),

    /* data_020ceba8 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, gDuelEffectsMeshes.entries, 0x32800, 0x0),
    SC_JUMP(gEffectE0002MeshTextureSelectCommands[110]),

    /* data_020cebc0 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, gDuelEffectsMeshes.entries, 0x32c00, 0x0),
    SC_JUMP(gEffectE0002MeshTextureSelectCommands[110]),

    /* data_020cebd8 */
    SC_FILE_PATH(OPERAND_VALUE, 34),
    SC_RETURN,
};
