#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

u32 gStaffRollPageLoadCommands[] = {
    SC_SET(3, 1),
    SC_CALCULATE(OPERAND_VALUE, SC_ADD, 3, 2),
    SC_BG_LAYER(OPERAND_NUMBER, 6),
    SC_BACKGROUND(OPERAND_VALUE, 3, gStaffRollBackgrounds),
    SC_BG_PRIORITY(OPERAND_NUMBER, 3),
    SC_BG_POSITION(OPERAND_NUMBER, 0, 0),
    SC_RETURN,
};
