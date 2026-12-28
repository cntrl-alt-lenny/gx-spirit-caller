#include "../game/angle_tables.h"

#include "game/ov002_banner.h"
#include <nnsys/g2d.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { u32 attr; u16 tile; u16 pad; } Oam;
extern struct { u32 unused; u32 low:3, next:2, rest:27; } gSave;
extern char gOv002_DuelSpriteOamManager[], gOv002_BoardOamManager[];
extern void Ov002_AnimateRoundBanner(Ov002Banner *banner);
extern void Ov002_AnimateOpeningBanner(Ov002Banner *banner);
extern void MTX_SetScale22_(int *matrix, int a, int b);

static inline void pos(Oam *o, int y, int x) {
    o->attr = (o->attr & 0xfe00ff00) | (y & 255) | ((x & 511) << 16);
}

static inline void tile(Oam *o, int t) {
    o->tile = (o->tile & ~0x3ff) | t;
}

static inline void small(Oam *o, int x, int y, int t) {
    pos(o, y, x);
    tile(o, t);
}

void Ov002_DrawDuelBanner(Ov002Banner *banner) {
    switch (banner->mode) {
    case BANNER_ROUND:
        Ov002_AnimateRoundBanner(banner);
        break;
    case BANNER_OPENING:
        Ov002_AnimateOpeningBanner(banner);
        break;
    case BANNER_PICTURE: {
        Oam sprite;
        int angle = banner->step;
        int y;
        if (angle >= 32) {
            angle = 32;
        }
        angle = (angle << 10) >> 4;
        y = gSinCosTable[angle * 2 + 1];
        sprite.attr = 0xc0002000;
        sprite.tile = 0x7593;
        y = ((y << 7) >> 12) - 32;
        if (y - 40 > -64) {
            int x = ((int)gSave.next % 2) ? -12 : 12;
            sprite.attr = (sprite.attr & 0xfe00ff00) | ((y - 40) & 255) | (((x + 96) & 511) << 16);
            NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &sprite, 1);
        } else {
            small(&sprite, 96, y + 224, 0x23c);
            sprite.attr &= ~0xc00;
            sprite.tile &= ~0xf000;
            NNS_G2dEntryOamManagerOam(gOv002_DuelSpriteOamManager, &sprite, 1);
        }
        if (banner->step >= 48) {
            banner->mode = BANNER_NONE;
        }
        break;
    }
    case BANNER_LEVEL_UP: {
        Oam sprite;
        int frame = (banner->step / 4) % 4;
        int width = 32;
        int half;
        switch (gSave.low) {
        case 4:
        case 5:
            frame = (banner->step / 4) % 2;
            width = 64;
            break;
        }
        sprite.attr = (width == 32 ? 0xc0004000 : 0xc0000000) | 0x2000;
        sprite.tile = 0x1000;
        if (banner->step < 16) {
            int matrix[4];
            MTX_SetScale22_(matrix, 0x1000, 0x10000 / (banner->step + 1));
            sprite.attr = (sprite.attr & 0xc1fffcff) | 0x100 |
                    (NNS_G2dEntryOamManagerAffine(gOv002_BoardOamManager, matrix) << 25);
        } else if (banner->step > 80) {
            int matrix[4];
            MTX_SetScale22_(matrix, 0x1000, 0x10000 / (97 - banner->step));
            sprite.attr = (sprite.attr & 0xc1fffcff) | 0x100 |
                    (NNS_G2dEntryOamManagerAffine(gOv002_BoardOamManager, matrix) << 25);
        }
        for (half = 0; half < 2; half++) {
            int offset = 0xb980 + (width << 6) * (frame * 2 + half);
            pos(&sprite, 78 - width / 2, 64 + half * 64);
            tile(&sprite, offset / 128);
            NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &sprite, 1);
        }
        if (banner->step >= 96) {
            banner->mode = BANNER_NONE;
        }
        break;
    }
    }
}
