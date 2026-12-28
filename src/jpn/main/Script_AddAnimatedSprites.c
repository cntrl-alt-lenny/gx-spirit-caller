#include "../game/script_objects.h"

extern Sprite *SpriteList_AddAnimation(int engine, CellAnimation *anim, int *position,
        unsigned short affineIndex, int doubleSize, void *matrix, int order, int priority,
        int pictureOffset, int palette, int mode, int mosaic);

int Script_AddAnimatedSprites(ScriptSprite *sprite) {
    int xs[2];

    ScriptCellSet *set = &sprite->animated.set;
    int i;

    xs[0] = (sprite->pos.x >> 4) << 12;
    xs[1] = (sprite->pos.y >> 4) << 12;
    for (i = 0; i < SCRIPT_SPRITE_CELLS; i++) {
        void *p;

        if (i >= sprite->animated.data.animationCount) {
            continue;
        }
        if (!(set->mask & (1 << i))) {
            continue;
        }
        p = set->cellAnimations[i];
        if (p == 0) {
            continue;
        }
        SpriteList_AddAnimation(sprite->screen == 0 ? 1 : 2, p, xs, 0, 0, 0, sprite->order,
            sprite->priority, sprite->animated.data.pictureOffset,
            sprite->animated.data.paletteOffset, sprite->blend ? 1 : 0, 0);
    }
    return 1;
}
