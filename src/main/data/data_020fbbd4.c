#include "game/script_commands.h"

extern u32 gRecipeListAnimatedSpriteWait[];
extern int gRecipeListAnimatedSpriteReturn;
extern u32 gRecipeListAnimatedSpritePlayback[];
extern u32 gRecipeListAnimatedSpriteOrder[];
extern unsigned char gRecipeListAnimatedSpritePosition[];
extern u32 gRecipeListAnimatedSpritePaletteTransition[];

u32 data_020fbbd4[29] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x1, 0, gRecipeListAnimatedSpriteReturn),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x100, 0, data_020fbbd4[10]),
    SC_CALL(gRecipeListAnimatedSpritePlayback),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xfeff),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x80, 0, data_020fbbd4[17]),
    SC_CALL(gRecipeListAnimatedSpriteOrder),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xff7f),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x40, 0, data_020fbbd4[24]),
    SC_CALL(gRecipeListAnimatedSpritePosition),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xffbf),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x8, 0, gRecipeListAnimatedSpriteWait),
    SC_CALL(gRecipeListAnimatedSpritePaletteTransition),
};
