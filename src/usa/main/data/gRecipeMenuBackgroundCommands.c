#include "../../game/script_commands.h"

extern ScriptBackgroundData gTrunkBackgrounds[];

u32 gRecipeMenuBackgroundCommands[7] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x1),
    SC_BG_LAYER(OPERAND_NUMBER, 4),
    SC_BACKGROUND(OPERAND_NUMBER, 23, gTrunkBackgrounds),
    SC_BG_PRIORITY(OPERAND_NUMBER, 3),
    SC_STOP,
};
