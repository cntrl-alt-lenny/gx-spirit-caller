#include "../game/ov008_core.h"

/* Frees one set of sprites. The second turn looks at the same set and does nothing: the original
 * never frees SPRITES_RARITY. */
void Ov008_FreeSprites(SpriteSet *set) {
    int i;

    for (i = 0; i < 2; i++) {
        if (set->loaded[0] != 0) {
            SpriteSet_Free(set->animations, set->sprites, set->loaded);
            set->loaded[1] = 0;
            set->loaded[0] = 0;
        }
    }
}
