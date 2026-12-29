#include "game/script_commands.h"
#include "game/script_fragments.h"

u32 gDuelEffectsMainCamera_State27[9] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 0, 1),
    SC_MOVE_TARGET(OPERAND_NUMBER, SC_ASYNC, 30, 0, 0, 0),
    SC_MOVE_EYE(OPERAND_NUMBER, SC_ASYNC, 30, 0, 224, 272),
    SC_WAIT(OPERAND_NUMBER, 30),
};
