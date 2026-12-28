#include "game/script_assets.h"
#include "game/script_commands.h"

u32 data_020c7a78[] = {
    SC_SET(3, 1),
    SC_CALCULATE(OPERAND_VALUE, SC_ADD, 3, 2),
    SC_BG_LAYER(OPERAND_NUMBER, 6),
    SC_BACKGROUND(OPERAND_VALUE, 3, data_020c70e0),
    SC_BG_PRIORITY(OPERAND_NUMBER, 3),
    SC_BG_POSITION(OPERAND_NUMBER, 0, 0),
    SC_RETURN,
};
