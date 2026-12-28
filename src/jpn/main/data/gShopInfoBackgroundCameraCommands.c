#include "../../game/script_commands.h"
#include "../../game/script_lists.h"

u32 gShopInfoBackgroundCameraCommands[] = {
    SC_DEFAULT_VIEW,
    SC_SET_PRIORITY(OPERAND_NUMBER, 2),
    SC_SET_CLEAR_COLOUR(OPERAND_NUMBER, 0, 0, 0, 0),
    SC_SET_TARGET(OPERAND_NUMBER, 0, 16, 0),
    SC_SET_EYE(OPERAND_NUMBER, 0, 176, 336),
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 0, 1),
    SC_WAIT(OPERAND_NUMBER, 15),
    SC_SET_CLEAR_COLOUR(OPERAND_NUMBER, 31, 0, 0, 0),
    SC_REQUEST(OPERAND_NUMBER, 0),
    SC_STOP,
};
