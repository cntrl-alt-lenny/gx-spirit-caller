#include "../../game/script_commands.h"

extern ScriptBackgroundData gTrunkBackgrounds[];

u32 gRecipeListBackgroundLoop[19] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x800, 0, gRecipeListBackgroundLoop[7]),
    SC_CALL(gRecipeListBackgroundLoop[11]),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xf7ff),

    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(gRecipeListBackgroundLoop),
    SC_RETURN,

    SC_UNLOAD_BACKGROUND,
    SC_SET(44, 26),
    SC_CALCULATE(OPERAND_VALUE, SC_ADD, 44, 3),
    SC_BACKGROUND(OPERAND_VALUE, 44, gTrunkBackgrounds),
    SC_BG_PRIORITY(OPERAND_NUMBER, 3),
    SC_RETURN,
};
