#include "../../game/list_scripts.h"
#include "../../game/script_commands.h"

#include "../../game/script_fragments.h"

u32 gRecipeListAnimatedSpriteUpdate[29] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x1, 0, gRecipeListAnimatedSpriteReturn),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x100, 0, gRecipeListAnimatedSpriteUpdate[10]),
    SC_CALL(gRecipeListAnimatedSpritePlayback),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xfeff),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x80, 0, gRecipeListAnimatedSpriteUpdate[17]),
    SC_CALL(gRecipeListAnimatedSpriteOrder),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xff7f),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x40, 0, gRecipeListAnimatedSpriteUpdate[24]),
    SC_CALL(gRecipeListAnimatedSpritePosition),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xffbf),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x8, 0, gRecipeListAnimatedSpriteWait),
    SC_CALL(gRecipeListAnimatedSpritePaletteTransition),
};
