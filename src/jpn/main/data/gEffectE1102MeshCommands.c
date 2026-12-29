#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

u32 gEffectE1102MeshCommands[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 0, 0, gEffectE1102MeshCommands[13]),
    SC_SET_MESH(OPERAND_NUMBER, 12, gDuelEffectsMeshes.entries),
    SC_FILE_PATH(OPERAND_NUMBER, 61),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_WAIT_LOAD,
    SC_UNLOAD_MODEL,
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 20, 1),
    SC_JUMP(gEffectE1102MeshCommands[23]),

    /* data_020d3590 */
    SC_SET_MESH(OPERAND_NUMBER, 13, gDuelEffectsMeshes.entries),
    SC_FILE_PATH(OPERAND_NUMBER, 62),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_WAIT_LOAD,
    SC_UNLOAD_MODEL,
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 20, 2),
    SC_JUMP(gEffectE1102MeshCommands[23]),

    /* data_020d35b8 */
    SC_SET_MESH(OPERAND_NUMBER, 11, gDuelEffectsMeshes.entries),
    SC_FILE_PATH(OPERAND_NUMBER, 60),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_WAIT_LOAD,
    SC_UNLOAD_MODEL,
    SC_STOP,
    0, 0, 0,
};
