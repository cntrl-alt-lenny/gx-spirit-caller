#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

extern unsigned char gBattleSupportsStopCommands[];

u32 gBattleSupportsModelCommands[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 1, 0, gBattleSupportsStopCommands),
    SC_COPY(34, 45),
    SC_CALL(gBattleSupportsModelCommands[7]),
    SC_STOP,

    /* data_020cd024 */
    SC_COPY(48, 34),
    SC_CALCULATE(OPERAND_NUMBER, SC_SUBTRACT, 48, 0),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 16, 0, gBattleSupportsModelCommands[78]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 17, 0, gBattleSupportsModelCommands[84]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 18, 0, gBattleSupportsModelCommands[90]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 19, 0, gBattleSupportsModelCommands[96]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 20, 0, gBattleSupportsModelCommands[102]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 21, 0, gBattleSupportsModelCommands[108]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 22, 0, gBattleSupportsModelCommands[114]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 23, 0, gBattleSupportsModelCommands[120]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 24, 0, gBattleSupportsModelCommands[126]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 25, 0, gBattleSupportsModelCommands[132]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 26, 0, gBattleSupportsModelCommands[138]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 31, 0, gBattleSupportsModelCommands[144]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 32, 0, gBattleSupportsModelCommands[150]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 33, 0, gBattleSupportsModelCommands[156]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 34, 0, gBattleSupportsModelCommands[162]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 35, 0, gBattleSupportsModelCommands[168]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 36, 0, gBattleSupportsModelCommands[174]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 37, 0, gBattleSupportsModelCommands[180]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 38, 0, gBattleSupportsModelCommands[186]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 39, 0, gBattleSupportsModelCommands[192]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 40, 0, gBattleSupportsModelCommands[198]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 41, 0, gBattleSupportsModelCommands[204]),
    SC_JUMP(gBattleSupportsModelCommands[78]),

    /* data_020cd140 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, gDuelEffectsMeshes.entries, 0x34000, 0x0),
    SC_JUMP(gBattleSupportsModelCommands[210]),

    /* data_020cd158 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, gDuelEffectsMeshes.entries, 0x34100, 0x0),
    SC_JUMP(gBattleSupportsModelCommands[210]),

    /* data_020cd170 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, gDuelEffectsMeshes.entries, 0x34200, 0x0),
    SC_JUMP(gBattleSupportsModelCommands[210]),

    /* data_020cd188 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, gDuelEffectsMeshes.entries, 0x34300, 0x0),
    SC_JUMP(gBattleSupportsModelCommands[210]),

    /* data_020cd1a0 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, gDuelEffectsMeshes.entries, 0x34400, 0x0),
    SC_JUMP(gBattleSupportsModelCommands[210]),

    /* data_020cd1b8 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, gDuelEffectsMeshes.entries, 0x34500, 0x0),
    SC_JUMP(gBattleSupportsModelCommands[210]),

    /* data_020cd1d0 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, gDuelEffectsMeshes.entries, 0x34600, 0x0),
    SC_JUMP(gBattleSupportsModelCommands[210]),

    /* data_020cd1e8 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, gDuelEffectsMeshes.entries, 0x34700, 0x0),
    SC_JUMP(gBattleSupportsModelCommands[210]),

    /* data_020cd200 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, gDuelEffectsMeshes.entries, 0x34800, 0x0),
    SC_JUMP(gBattleSupportsModelCommands[210]),

    /* data_020cd218 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, gDuelEffectsMeshes.entries, 0x34900, 0x0),
    SC_JUMP(gBattleSupportsModelCommands[210]),

    /* data_020cd230 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, gDuelEffectsMeshes.entries, 0x34a00, 0x0),
    SC_JUMP(gBattleSupportsModelCommands[210]),

    /* data_020cd248 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, gDuelEffectsMeshes.entries, 0x34f00, 0x0),
    SC_JUMP(gBattleSupportsModelCommands[210]),

    /* data_020cd260 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, gDuelEffectsMeshes.entries, 0x35000, 0x0),
    SC_JUMP(gBattleSupportsModelCommands[210]),

    /* data_020cd278 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, gDuelEffectsMeshes.entries, 0x35100, 0x0),
    SC_JUMP(gBattleSupportsModelCommands[210]),

    /* data_020cd290 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, gDuelEffectsMeshes.entries, 0x35200, 0x0),
    SC_JUMP(gBattleSupportsModelCommands[210]),

    /* data_020cd2a8 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, gDuelEffectsMeshes.entries, 0x35300, 0x0),
    SC_JUMP(gBattleSupportsModelCommands[210]),

    /* data_020cd2c0 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, gDuelEffectsMeshes.entries, 0x35400, 0x0),
    SC_JUMP(gBattleSupportsModelCommands[210]),

    /* data_020cd2d8 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, gDuelEffectsMeshes.entries, 0x35500, 0x0),
    SC_JUMP(gBattleSupportsModelCommands[210]),

    /* data_020cd2f0 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, gDuelEffectsMeshes.entries, 0x35600, 0x0),
    SC_JUMP(gBattleSupportsModelCommands[210]),

    /* data_020cd308 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, gDuelEffectsMeshes.entries, 0x35700, 0x0),
    SC_JUMP(gBattleSupportsModelCommands[210]),

    /* data_020cd320 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, gDuelEffectsMeshes.entries, 0x35800, 0x0),
    SC_JUMP(gBattleSupportsModelCommands[210]),

    /* data_020cd338 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, gDuelEffectsMeshes.entries, 0x35900, 0x0),
    SC_JUMP(gBattleSupportsModelCommands[210]),

    /* data_020cd350 */
    SC_FILE_PATH(OPERAND_VALUE, 34),
    SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 64, 64, 64),
    SC_RETURN,
};
