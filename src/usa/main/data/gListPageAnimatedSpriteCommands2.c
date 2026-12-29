#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

extern int gListPageAnimatedSpriteReset;

u32 gListPageAnimatedSpriteCommands2[26] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x1),
    SC_SCREEN(OPERAND_NUMBER, 1),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 34, 30, 0, gListPageAnimatedSpriteCommands2[10]),
    SC_ANIMATED_SPRITE(OPERAND_NUMBER, 2, gTrunkAndListAnimations.entries),
    SC_JUMP(gListPageAnimatedSpriteCommands2[15]),

    SC_SHARED_ANIMATION(OPERAND_NUMBER, 2, gTrunkAndListAnimations.entries, 73),
    SC_JUMP(gListPageAnimatedSpriteCommands2[15]),

    SC_ANIMATION_MASK(OPERAND_NUMBER, OPERAND_NUMBER, -1, 0),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 0),

    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x1),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 1),
    SC_CALL(gListPageAnimatedSpriteReset),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 0),
    SC_JUMP(gListPageAnimatedSpriteCommands2[18]),
};

u32 gListPageAnimatedSpriteCommands4[26] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x1),
    SC_SCREEN(OPERAND_NUMBER, 1),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 34, 0, 0, gListPageAnimatedSpriteCommands4[10]),
    SC_ANIMATED_SPRITE(OPERAND_NUMBER, 4, gTrunkAndListAnimations.entries),
    SC_JUMP(gListPageAnimatedSpriteCommands4[15]),

    SC_SHARED_ANIMATION(OPERAND_NUMBER, 4, gTrunkAndListAnimations.entries, 100),
    SC_JUMP(gListPageAnimatedSpriteCommands4[15]),

    SC_ANIMATION_MASK(OPERAND_NUMBER, OPERAND_NUMBER, -1, 0),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 0),

    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x1),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 1),
    SC_CALL(gListPageAnimatedSpriteReset),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 0),
    SC_JUMP(gListPageAnimatedSpriteCommands4[18]),
};
