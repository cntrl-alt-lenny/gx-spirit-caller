#include "../game/ov016_core.h"

/* Frees the sprites of the lower screen, and hides every layer. */
int Ov016_FreeMenu(FriendMenu *menu) {
    if (menu->sprites.files[0] != 0) {
        SpriteSet_Free(menu->sprites.animationBank, menu->sprites.sprites, menu->sprites.files);
        menu->sprites.files[1] = 0;
        menu->sprites.files[0] = 0;
    }
    REG_DISPCNT &= ~PLANES_MASK;
    REG_DB_DISPCNT &= ~PLANES_MASK;
    return 1;
}
