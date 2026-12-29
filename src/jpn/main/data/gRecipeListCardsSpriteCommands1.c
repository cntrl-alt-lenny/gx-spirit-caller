#include "../../game/script_commands.h"

extern int gRecipeListCardsSpriteReset;
extern u32 gRecipeListCardsSpriteDispatch[];

u32 gRecipeListCardsSpriteCommands1[15] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x1),
    SC_SCREEN(OPERAND_NUMBER, 0),
    SC_CALL(gRecipeListCardsSpriteDispatch),
    SC_HIDE_WHILE_LOADING(OPERAND_NUMBER, 1),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 0),

    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x1),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 1),
    SC_CALL(gRecipeListCardsSpriteReset),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 0),
    SC_JUMP(gRecipeListCardsSpriteCommands1[7]),
};
