#include "../../game/script_commands.h"

extern ScriptBackgroundData gTrunkBackgrounds[];

u32 data_020f8fe8[6] = {
    SC_CALCULATE(OPERAND_VALUE, SC_ADD, 44, 3),
    SC_BACKGROUND(OPERAND_VALUE, 44, gTrunkBackgrounds),
    SC_BG_PRIORITY(OPERAND_NUMBER, 3),
    SC_RETURN,
};
