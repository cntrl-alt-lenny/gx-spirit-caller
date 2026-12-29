#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

extern int gRecipeListAnimatedSpriteReset;

u32 gRecipeListAnimatedSpriteCommands8[26] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x1),
    SC_SCREEN(OPERAND_NUMBER, 1),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 34, 0, 0, gRecipeListAnimatedSpriteCommands8[10]),
    SC_ANIMATED_SPRITE(OPERAND_NUMBER, 8, gTrunkAndListAnimations.entries),
    SC_JUMP(gRecipeListAnimatedSpriteCommands8[15]),

    SC_SHARED_ANIMATION(OPERAND_NUMBER, 8, gTrunkAndListAnimations.entries, 0),
    SC_JUMP(gRecipeListAnimatedSpriteCommands8[15]),

    SC_ANIMATION_MASK(OPERAND_NUMBER, OPERAND_NUMBER, -1, 0),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 0),

    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x1),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 1),
    SC_CALL(gRecipeListAnimatedSpriteReset),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 0),
    SC_JUMP(gRecipeListAnimatedSpriteCommands8[18]),
};
