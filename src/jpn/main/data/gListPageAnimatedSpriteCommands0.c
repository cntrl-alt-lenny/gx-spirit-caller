#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

extern int gListPageAnimatedSpriteReset;

u32 gListPageAnimatedSpriteCommands0[37] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x1),
    SC_SCREEN(OPERAND_NUMBER, 1),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 34, 0, 0, gListPageAnimatedSpriteCommands0[10]),
    SC_ANIMATED_SPRITE(OPERAND_NUMBER, 0, gTrunkAndListAnimations.entries),
    SC_JUMP(gListPageAnimatedSpriteCommands0[15]),

    SC_SHARED_ANIMATION(OPERAND_NUMBER, 0, gTrunkAndListAnimations.entries, 43),
    SC_JUMP(gListPageAnimatedSpriteCommands0[15]),

    SC_ANIMATION_MASK(OPERAND_NUMBER, OPERAND_NUMBER, -1, 0),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 0),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 34, 0, 0, gListPageAnimatedSpriteCommands0[29]),
    SC_SPRITE_OFFSETS(SCRIPT_KEEP, 512),
    SC_PALETTE_TRANSITION(OPERAND_NUMBER, OPERAND_NUMBER, -8, 0),
    SC_SPRITE_OFFSETS(SCRIPT_KEEP, 0),

    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x1),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 1),
    SC_CALL(gListPageAnimatedSpriteReset),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 0),
    SC_JUMP(gListPageAnimatedSpriteCommands0[29]),
};
