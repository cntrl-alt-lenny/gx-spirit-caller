#include "../../game/script_commands.h"

u32 gRecipeMenuSpritePaletteTransition[23] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x20, 0, gRecipeMenuSpritePaletteTransition[12]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 33, 0x20, 0, gRecipeMenuSpritePaletteTransition[21]),
    SC_PALETTE_TRANSITION(OPERAND_NUMBER, OPERAND_NUMBER, 10, 60),
    SC_CALCULATE(OPERAND_NUMBER, SC_OR, 33, 0x20),
    SC_JUMP(gRecipeMenuSpritePaletteTransition[21]),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 33, 0x20, 0, gRecipeMenuSpritePaletteTransition[21]),
    SC_PALETTE_TRANSITION(OPERAND_NUMBER, OPERAND_NUMBER, -2, 0),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 33, 0xffdf),
    SC_JUMP(gRecipeMenuSpritePaletteTransition[21]),

    SC_RETURN,
    0, /* Unexplained trailing word. */
};
