#include "../game/ov016_core.h"

/* Loads the sprites of a page for the lower screen. */
void Ov016_LoadSprites(FriendMenu *menu, SpriteFiles *files) {
    Sprite_DoNothing();
    Os_WaitForVBlank();
    SpriteSet_Load(&menu->sprites.animationBank, &menu->sprites.cellBank, menu->sprites.sprites, 0,
        0, ENGINE_SUB, files, 1, EXTENDED_PALETTE_SIZE, menu->sprites.files);
}
