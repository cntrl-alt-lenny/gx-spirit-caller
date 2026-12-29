#include "../../game/picture_scripts.h"
#include "../../game/script_commands.h"

#include "../../game/script_fragments.h"

u32 gMonsterViewCameraByMode[16] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 2, 0, 0, gMonsterViewCameraByMode[9]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 2, 1, 0, gMonsterViewCameraMode1),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 2, 2, 0, gMonsterViewCameraMode2),

    SC_SET_TARGET(OPERAND_NUMBER, 32, 40, -48),
    SC_SET_EYE(OPERAND_NUMBER, 32, 40, 64),
    SC_RETURN,
};
