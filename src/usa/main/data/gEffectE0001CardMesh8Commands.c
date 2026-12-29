#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

u32 gEffectE0001CardMesh8Commands[] = {
    SC_SET_MESH(OPERAND_NUMBER, 8, gDuelEffectsMeshes.entries),
    SC_FILE_PATH(OPERAND_NUMBER, 58),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_WAIT(OPERAND_NUMBER, 3),
    SC_UNLOAD_MODEL,
    SC_STOP,
    0, 0,
};
