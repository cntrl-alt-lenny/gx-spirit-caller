#include "../../game/script_commands.h"
#include "../../game/script_fragments.h"

u32 gMonsterViewCameraClearColour[5] = {
    SC_SET_CLEAR_COLOUR(OPERAND_NUMBER, 31, 0, 0, 0),
    SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
    SC_STOP,
};
