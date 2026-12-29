#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

u32 gEffectE1109Mesh12Then8[] = {
    SC_SET_MESH(OPERAND_NUMBER, 12, gDuelEffectsMeshes.entries),
    SC_FILE_PATH(OPERAND_NUMBER, 58),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_WAIT(OPERAND_NUMBER, 3),
    SC_UNLOAD_MODEL,
    SC_WAIT(OPERAND_NUMBER, 2),
    SC_SET_MESH(OPERAND_NUMBER, 8, gDuelEffectsMeshes.entries),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),

    /* data_020d41d8 */
    SC_FILE_PATH(OPERAND_NUMBER, 59),
    SC_WAIT(OPERAND_NUMBER, 60),
    SC_JUMP(gEffectE1109Mesh12Then8[10]),
    SC_UNLOAD_MODEL,
    SC_STOP,
};
