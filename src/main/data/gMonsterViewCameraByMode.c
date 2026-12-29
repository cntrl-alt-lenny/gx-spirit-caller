#include "game/script_commands.h"

extern unsigned char gMonsterViewCameraMode1[];
extern u32 gMonsterViewCameraMode2[];

u32 gMonsterViewCameraByMode[16] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 2, 0, 0, gMonsterViewCameraByMode[9]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 2, 1, 0, gMonsterViewCameraMode1),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 2, 2, 0, gMonsterViewCameraMode2),

    SC_SET_TARGET(OPERAND_NUMBER, 32, 40, -48),
    SC_SET_EYE(OPERAND_NUMBER, 32, 40, 64),
    SC_RETURN,
};
