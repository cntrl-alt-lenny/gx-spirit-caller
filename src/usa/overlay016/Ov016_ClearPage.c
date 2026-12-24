#include "../game/ov016_core.h"

/* Clears the maps of a page and frees its sprites, before the next page. */
int Ov016_ClearPage(FriendMenu *menu) {
    MIi_CpuClearFast(0, G2_GetBG1ScrPtr(), 2 * MAP_SIZE);
    MIi_CpuClearFast(0, G2_GetBG2ScrPtr(), 2 * MAP_SIZE);
    MIi_CpuClearFast(0, G2S_GetBG2ScrPtr(), MAP_SIZE);
    if (menu->sprites.files[0] != 0) {
        SpriteSet_Free(menu->sprites.animationBank, menu->sprites.sprites, menu->sprites.files);
        menu->sprites.files[1] = 0;
        menu->sprites.files[0] = 0;
    }
    return 1;
}
