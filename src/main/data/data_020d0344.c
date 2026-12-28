#include "game/script_commands.h"

u32 data_020d0344[] = {
    SC_SET(48, 0),
    SC_JUMP_IF(OPERAND_NUMBER, SC_LT, 45, 256, 0, data_020d0344[9]),
    SC_COPY(48, 45),
    SC_CALCULATE(OPERAND_NUMBER, SC_DIVIDE, 48, 256),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 45, 255),

    /* data_020d0368 */
    SC_RETURN,
    0,
};
