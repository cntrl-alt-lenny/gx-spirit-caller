#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

extern int gRecipeListAnimatedSpriteReset;

u32 gRecipeListAnimatedSpriteCommands12[16] = {
    SC_SCREEN(OPERAND_NUMBER, 1),
    SC_ANIMATED_SPRITE(OPERAND_NUMBER, 12, gTrunkAndListAnimations.entries),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 0),

    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x1),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 1),
    SC_PALETTE_TRANSITION(OPERAND_NUMBER, OPERAND_NUMBER, 10, 60),
    SC_CALL(gRecipeListAnimatedSpriteReset),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 0),
    SC_PALETTE_TRANSITION(OPERAND_NUMBER, OPERAND_NUMBER, 0, 0),
    SC_JUMP(gRecipeListAnimatedSpriteCommands12[4]),
};
