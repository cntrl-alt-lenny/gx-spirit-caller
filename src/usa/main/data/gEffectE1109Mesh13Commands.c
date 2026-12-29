#include "../../game/effect_scripts.h"
#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

#include "../../game/script_fragments.h"

u32 gEffectE1109Mesh13Commands[] = {
    SC_CALL(gEffectE1109SplitFlags),
    SC_JUMP_IF(OPERAND_NUMBER, SC_LT, 45, 5, 0, gEffectE1109Mesh13Stop),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 34, 0, 0, gEffectE1109Mesh13Stop),
    SC_WAIT(OPERAND_NUMBER, 4),
    SC_SET_MESH(OPERAND_NUMBER, 13, gDuelEffectsMeshes.entries),
    SC_FILE_PATH(OPERAND_NUMBER, 63),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_WAIT(OPERAND_NUMBER, 3),
    SC_UNLOAD_MODEL,
};
