#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

u32 gMonsterViewModel1Commands[12] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 0, 0x2000),
    SC_SET_MESH(OPERAND_NUMBER, 8, gDuelEffectsMeshes.entries),
    SC_FILE_PATH(OPERAND_NUMBER, 0),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),

    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 0, 0x2000),
    SC_FILE_PATH(OPERAND_NUMBER, 0),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(gMonsterViewModel1Commands[6]),
};
