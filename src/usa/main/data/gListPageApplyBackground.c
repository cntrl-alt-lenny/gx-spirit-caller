#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

u32 gListPageApplyBackground[6] = {
    SC_CALCULATE(OPERAND_VALUE, SC_ADD, 44, 3),
    SC_BACKGROUND(OPERAND_VALUE, 44, gTrunkBackgrounds),
    SC_BG_PRIORITY(OPERAND_NUMBER, 3),
    SC_RETURN,
};
