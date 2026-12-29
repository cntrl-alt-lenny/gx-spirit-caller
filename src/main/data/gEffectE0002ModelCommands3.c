#include "game/script_assets.h"
#include "game/script_commands.h"

extern unsigned char gEffectE0002MeshFinishCommands[];

u32 gEffectE0002ModelCommands3[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 0, 0, gEffectE0002ModelCommands3[8]),
    SC_SET_MESH(OPERAND_NUMBER, 12, gDuelEffectsMeshes.entries),
    SC_FILE_PATH(OPERAND_NUMBER, 61),
    SC_JUMP(gEffectE0002MeshFinishCommands),

    /* data_020cece0 */
    SC_SET_MESH(OPERAND_NUMBER, 13, gDuelEffectsMeshes.entries),
    SC_FILE_PATH(OPERAND_NUMBER, 62),
    SC_JUMP(gEffectE0002MeshFinishCommands),
};
