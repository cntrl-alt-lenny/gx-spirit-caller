#include "../../game/script_commands.h"
#include "../../game/script_jumps.h"

extern ScriptSpriteData gTrunkSprites[];

u32 gRecipeMenuSprite8Commands[16] = {
    SC_SCREEN(OPERAND_NUMBER, 1),
    SC_SPRITE(OPERAND_NUMBER, 28, gTrunkSprites),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 0),

    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x1),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 1),
    SC_PALETTE_TRANSITION(OPERAND_NUMBER, OPERAND_NUMBER, 10, 60),
    SC_CALL(gRecipeMenuSpriteReset),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 0),
    SC_PALETTE_TRANSITION(OPERAND_NUMBER, OPERAND_NUMBER, 0, 0),
    SC_JUMP(gRecipeMenuSprite8Commands[4]),
};
