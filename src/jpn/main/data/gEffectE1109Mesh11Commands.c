#include "../../game/effect_scripts.h"
#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

#include "../../game/script_fragments.h"

u32 gEffectE1109Mesh11Commands[] = {
    SC_CALL(gEffectE1109SplitFlags),
    SC_JUMP_IF(OPERAND_NUMBER, SC_LT, 45, 3, 0, gEffectE1109Mesh11Stop),
    SC_WAIT(OPERAND_NUMBER, 2),
    SC_SET_MESH(OPERAND_NUMBER, 11, gDuelEffectsMeshes.entries),
    SC_FILE_PATH(OPERAND_NUMBER, 61),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_WAIT(OPERAND_NUMBER, 3),
    SC_UNLOAD_MODEL,
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 34, 0, 0, gEffectE1109Mesh11Stop),
    SC_WAIT(OPERAND_NUMBER, 100),

    /* data_020d4284 */
    SC_FILE_PATH(OPERAND_NUMBER, 61),
    SC_WAIT(OPERAND_NUMBER, 60),
    SC_JUMP(gEffectE1109Mesh11Commands[16]),
};
