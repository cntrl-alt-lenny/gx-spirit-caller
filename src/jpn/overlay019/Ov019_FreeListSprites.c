#include "../game/ov019_core.h"

int Ov019_FreeListSprites(DuelistList *list) {
    if (list->sprites.files[0] != 0) {
        SpriteSet_Free(list->sprites.animationBank, list->sprites.sprites, list->sprites.files);
        list->sprites.files[1] = 0;
        list->sprites.files[0] = 0;
    }
    return 1;
}
