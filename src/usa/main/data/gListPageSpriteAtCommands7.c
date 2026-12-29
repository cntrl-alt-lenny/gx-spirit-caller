#include "../../game/list_scripts.h"
#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

#define LIST_SPRITE_AT(n) { \
        SC_SCREEN(OPERAND_NUMBER, 1), \
        SC_SPRITE_AT(OPERAND_NUMBER, n, gTrunkSprites, 0, 1024), \
        SC_JUMP(gListPageSpriteHide), \
}

/* In this group, reverse the first six definitions and keep sprite 13 last for layout. */
u32 gListPageSpriteAtCommands12[7] = LIST_SPRITE_AT(12);
u32 gListPageSpriteAtCommands11[7] = LIST_SPRITE_AT(11);
u32 gListPageSpriteAtCommands10[7] = LIST_SPRITE_AT(10);
u32 gListPageSpriteAtCommands9[7] = LIST_SPRITE_AT(9);
u32 gListPageSpriteAtCommands8[7] = LIST_SPRITE_AT(8);
u32 gListPageSpriteAtCommands7[7] = LIST_SPRITE_AT(7);
u32 gListPageSpriteAtCommands13[7] = LIST_SPRITE_AT(13);
