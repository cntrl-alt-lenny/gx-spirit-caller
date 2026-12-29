#include "../../game/effect_scripts.h"
#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

#include "../../game/script_fragments.h"

u32 gEffectE1109Mesh9Commands[] = {
    SC_CALL(gEffectE1109SplitFlags),
    SC_JUMP_IF(OPERAND_NUMBER, SC_LT, 45, 2, 0, gEffectE1109Mesh9Stop),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_SET_MESH(OPERAND_NUMBER, 9, gDuelEffectsMeshes.entries),
    SC_FILE_PATH(OPERAND_NUMBER, 60),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_WAIT(OPERAND_NUMBER, 3),
    SC_UNLOAD_MODEL,
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 34, 0, 0, gEffectE1109Mesh9Stop),
    SC_WAIT(OPERAND_NUMBER, 81),

    /* data_020d4230 */
    SC_FILE_PATH(OPERAND_NUMBER, 60),
    SC_WAIT(OPERAND_NUMBER, 60),
    SC_JUMP(gEffectE1109Mesh9Commands[16]),
};
