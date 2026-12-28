#include "../game/sprite_sizes.h"

#include <nitro/mi.h>

#include "../game/script_objects.h"

typedef struct {
    u32 attr01;
    unsigned short attr2;
} Attributes;

static inline void pack(Attributes *s, int x, int y, int palette, int mode, u32 size, int shape,
    int tile, int priority) {
    if (mode == 3) {
        s->attr01 = (((size & 12) << 12) | (size << 30)) | ((y & 255) | (mode << 10)) | ((x &
            511) << 16);
    } else {
        s->attr01 = (((size & 12) << 12) | (size << 30)) | (((y & 255) | (shape << 13)) | (mode <<
            10)) | ((x & 511) << 16);
    }
    s->attr2 = tile | (palette << 10) | (priority << 12);
}

int Script_AddSprite(ScriptSprite *sprite) {
    Attributes s;
    int offset;
    int size = sprite->still.data.size;
    int priority;
    Sprite *dst;

    if (sprite->still.frame != 0) {
        offset = sprite->still.data.colourMode == 1 ? 1 : 2;
        offset = (((int (*)[2])&gScriptSpriteSizes)[size][0] >> 3) * (((int (*)[2])gScriptSpriteSizes_Height)[size][0] >> 3) *
            sprite->still.frame >> offset;
    } else {
        offset = 0;
    }
    priority = sprite->still.data.colourMode == 1
        ? (u32)sprite->still.data.paletteOffset >> 9
        : (u32)sprite->still.data.paletteOffset >> 5;
    pack(&s, (sprite->pos.x >> 4) - (((int (*)[2])&gScriptSpriteSizes)[size][0] >> 1),
        (sprite->pos.y >> 4) - (((int (*)[2])gScriptSpriteSizes_Height)[size][0] >> 1), sprite->priority,
        sprite->blend ? 1 : 0, size, sprite->still.data.colourMode,
        offset + ((u32)sprite->still.data.pictureOffset >> 7), priority);
    if (sprite->screen == 0) {
        dst = SpriteList_Add(1, sprite->order);
    } else {
        dst = SpriteList_Add(2, sprite->order);
    }
    MIi_CpuCopy16(&s, dst, 6);
    return 1;
}
