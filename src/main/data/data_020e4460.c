#include "game/script_assets.h"
#include "game/script_commands.h"

u32 data_020e4460[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_GT, 37, 0, 0, data_020e4460[6]),
    SC_SET_VERTICES(OPERAND_NUMBER, 2, data_020cdd30.entries),
    SC_RETURN,

    /* data_020e4478 */
    SC_SET_VERTICES(OPERAND_NUMBER, 1, data_020cdd30.entries),
    SC_RETURN,
};
