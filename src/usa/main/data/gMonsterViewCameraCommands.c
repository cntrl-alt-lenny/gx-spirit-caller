#include "../../game/script_commands.h"
#include "../../game/script_lists.h"

u32 gMonsterViewCameraCommands[] = {
    SC_DEFAULT_VIEW,
    SC_SET_PRIORITY(OPERAND_NUMBER, 2),
    SC_SET_CLEAR_COLOUR(OPERAND_NUMBER, 31, 0, 0, 15),
    SC_SET_TARGET(OPERAND_NUMBER, 0, 40, -48),
    SC_SET_EYE(OPERAND_NUMBER, 0, 40, 64),
};
