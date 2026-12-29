#include "../../game/script_commands.h"

extern ScriptSpriteData gRecipeListSprites[];
extern int gRecipeFrameSpriteReset;

u32 gRecipeFrameSpriteScript[19] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x1),
    SC_SCREEN(OPERAND_NUMBER, 0),
    SC_SET(46, 2),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 44, 0, 0, gRecipeFrameSpriteScript[8]),
    SC_SET(46, 3),

    SC_SPRITE(OPERAND_VALUE, 46, gRecipeListSprites),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 0),

    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x1),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 1),
    SC_CALL(gRecipeFrameSpriteReset),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 0),
    SC_JUMP(gRecipeFrameSpriteScript[11]),
};
