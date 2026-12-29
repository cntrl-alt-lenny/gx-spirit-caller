#include "../../game/picture_scripts.h"
#include "../../game/script_commands.h"

#include "../../game/script_fragments.h"

u32 gMonsterViewCameraLoop[8] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 0, 0x8000, 0, gMonsterViewCameraClearColour),
    SC_CALL(gMonsterViewCameraByMode),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(gMonsterViewCameraLoop),
};
