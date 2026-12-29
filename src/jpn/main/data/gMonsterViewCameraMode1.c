#include "../../game/script_commands.h"
#include "../../game/script_fragments.h"

u32 gMonsterViewCameraMode1[7] = {
    SC_SET_TARGET(OPERAND_NUMBER, 0, 40, -48),
    SC_SET_EYE(OPERAND_NUMBER, 0, 40, 64),
    SC_RETURN,
};
