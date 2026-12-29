#include "../../game/list_scripts.h"
#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

#define LIST_SPRITE(n) { \
        SC_SCREEN(OPERAND_NUMBER, 1), \
        SC_SPRITE(OPERAND_NUMBER, n, gTrunkSprites), \
        SC_JUMP(gListPageSpriteHide), \
}

/* In this group, reverse the first seven definitions and keep sprite 13 last for layout. */
u32 gListPageSpriteCommands12[5] = LIST_SPRITE(12);
u32 gListPageSpriteCommands11[5] = LIST_SPRITE(11);
u32 gListPageSpriteCommands10[5] = LIST_SPRITE(10);
u32 gListPageSpriteCommands9[5] = LIST_SPRITE(9);
u32 gListPageSpriteCommands8[5] = LIST_SPRITE(8);
u32 gListPageSpriteCommands7[5] = LIST_SPRITE(7);
u32 gListPageSpriteCommands5[5] = LIST_SPRITE(5);
u32 gListPageSpriteCommands13[5] = LIST_SPRITE(13);
