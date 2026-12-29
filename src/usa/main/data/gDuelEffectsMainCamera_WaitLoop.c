#include "../../game/script_commands.h"

u32 gDuelEffectsMainCamera_WaitLoop[3] = {
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(gDuelEffectsMainCamera_WaitLoop),
};
