#include "../../game/script_commands.h"
#include "../../game/script_jumps.h"

extern u32 gRecipeMenuSpritePlayback[];
extern u32 gRecipeMenuSpriteOrder[];

u32 gRecipeMenuSpriteSlideIn[27] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 34, 0, 0, gRecipeMenuSpriteReset),
    SC_COPY(38, 35),
    SC_COPY(39, 36),
    SC_JUMP_IF(OPERAND_NUMBER, SC_GT, 34, 4, 0, gRecipeMenuSpriteSlideIn[12]),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 38, 240),
    SC_JUMP(gRecipeMenuSpriteSlideIn[16]),

    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 38, -240),
    SC_JUMP(gRecipeMenuSpriteSlideIn[16]),

    SC_CALL(gRecipeMenuSpritePlayback),
    SC_CALL(gRecipeMenuSpriteOrder),
    SC_SPRITE_POSITION(OPERAND_VALUE, 38, 39),
    SC_WAIT(OPERAND_VALUE, 46),
    SC_MOVE_SPRITE(OPERAND_VALUE, SC_BLOCK, 20, 35, 36, 0),
};
