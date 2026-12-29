#include "game/script_commands.h"

extern u32 gRecipeMenuSpriteWait[];
extern int gRecipeMenuSpriteReturn;
extern u32 gRecipeMenuSpritePlayback[];
extern u32 gRecipeMenuSpriteOrder[];
extern unsigned char gRecipeMenuSpritePosition[];
extern u32 gRecipeMenuSpritePaletteTransition[];

u32 data_020fbfec[29] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x1, 0, gRecipeMenuSpriteReturn),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x100, 0, data_020fbfec[10]),
    SC_CALL(gRecipeMenuSpritePlayback),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xfeff),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x80, 0, data_020fbfec[17]),
    SC_CALL(gRecipeMenuSpriteOrder),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xff7f),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x40, 0, data_020fbfec[24]),
    SC_CALL(gRecipeMenuSpritePosition),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xffbf),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x8, 0, gRecipeMenuSpriteWait),
    SC_CALL(gRecipeMenuSpritePaletteTransition),
};
