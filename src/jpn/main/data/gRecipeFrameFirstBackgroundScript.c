#include "../../game/script_commands.h"

extern ScriptBackgroundData data_020fa800[];

u32 gRecipeFrameFirstBackgroundScript[7] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x1),
    SC_BG_LAYER(OPERAND_NUMBER, 0),
    SC_BACKGROUND(OPERAND_NUMBER, 24, data_020fa800),
    SC_BG_PRIORITY(OPERAND_NUMBER, 1),
    SC_STOP,
};

u32 data_020fb65c[7] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x1),
    SC_BG_LAYER(OPERAND_NUMBER, 1),
    SC_BACKGROUND(OPERAND_NUMBER, 25, data_020fa800),
    SC_BG_PRIORITY(OPERAND_NUMBER, 0),
    SC_STOP,
};
