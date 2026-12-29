#include "../../game/effect_scripts.h"
#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

#include "../../game/script_fragments.h"

u32 gEffectE1109Mesh12Commands[] = {
    SC_CALL(gEffectE1109SplitFlags),
    SC_JUMP_IF(OPERAND_NUMBER, SC_LT, 45, 4, 0, gEffectE1109Mesh12Stop),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 34, 0, 0, gEffectE1109Mesh12Stop),
    SC_WAIT(OPERAND_NUMBER, 3),
    SC_SET_MESH(OPERAND_NUMBER, 12, gDuelEffectsMeshes.entries),
    SC_FILE_PATH(OPERAND_NUMBER, 62),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_WAIT(OPERAND_NUMBER, 3),
    SC_UNLOAD_MODEL,
};
