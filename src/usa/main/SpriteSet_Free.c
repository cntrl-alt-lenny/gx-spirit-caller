#include "../game/sprite_list.h"

void SpriteSet_Free(AnimationBank *animations, CellAnimation **sprites, void **loaded) {
    int i;

    for (i = 0; i < animations->count; i++) {
        Memory_FreeBlock(sprites[i]);
    }
    for (i = 0; i < 2; i++) {
        Memory_FreeBlock(loaded[i]);
    }
}
