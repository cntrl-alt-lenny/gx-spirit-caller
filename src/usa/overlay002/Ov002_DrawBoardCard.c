#include "../game/angle_tables.h"

#include "../game/ov002_board.h"

#include <nitro/g2.h>
#include <nnsys/g2d.h>

typedef struct { unsigned int attr; unsigned short tile, pad; } Sprite;
extern int gOv002_CardRotationAffines[];
extern char gOv002_BoardOamManager[];
extern Ov002SmallCardCache gOv002_SmallCardCache;
extern void MTX_Rot22_(int *matrix, int a, int b);
extern void MTX_ScaleApply22(int *in, int *out, int m01, int m23);
extern int Ov002_AcquireSmallCardTiles(Ov002SmallCardCache *cache, int cardId);
extern int Ov002_GetCardAnimationDelay(Ov002BoardCard *card);

static inline void set_sprite(Sprite *sprite, int x, int y, unsigned flags, int affine, int tile,
        int priority) {
    switch (flags) {
    case 0x100: case 0x300:
        sprite->attr = (y & 255) | ((affine << 25) | 0x2000) | 0x80000000 | ((x & 511) << 16) |
                flags;
        break;
    default:
        sprite->attr = ((x & 511) << 16) | ((y & 255) | 0x2000 | 0x80000000) | flags;
    }
    priority <<= 10;
    sprite->tile = ((unsigned)tile >> 7) | priority;
}

void Ov002_DrawBoardCard(Ov002BoardCard *card) {
    unsigned long flags;
    int tile, affine, x, y, priority;
    int matrix[4], scaled[4];
    Sprite sprite;

    if (card->active == 0) {
        return;
    }
    if (card->flip % 8 == 4) {
        return;
    }
    x = card->x - 16;
    y = card->y - 16;
    flags = 0;
    affine = 0;
    if (card->angle % 8 == 0 && card->flip == card->location.faceUp * 8) {
        switch (card->angle) {
        case 16:
            flags |= 0x30000000;
            break;
        case 8:
            flags |= 0x100;
            x--;
            affine = gOv002_CardRotationAffines[0];
            break;
        case 24:
            flags |= 0x100;
            y--;
            affine = gOv002_CardRotationAffines[1];
            break;
        }
    } else {
        int c;
        MTX_Rot22_(matrix, gSinCosTable[((card->angle << 11) >> 4) * 2],
                gSinCosTable[((card->angle << 11) >> 4) * 2 + 1]);
        c = gSinCosTable[(((int)(((unsigned)card->flip << 29) >> 17)) >> 4) * 2 + 1];
        if (c < 0) {
            c = -c;
        }
        MTX_ScaleApply22(matrix, scaled, 0x1000000 / c, 0x1000);
        flags |= 0x100;
        affine = NNS_G2dEntryOamManagerAffine(gOv002_BoardOamManager, scaled);
    }
    tile = Ov002_AcquireSmallCardTiles(&gOv002_SmallCardCache, (card->flip + 4) % 16 < 8 ? 0 :
            card->cardId);
    priority = 2 - (Ov002_GetCardAnimationDelay(card) > 0);
    set_sprite(&sprite, x, y, flags, affine, tile, priority);
    if (card->flashTicks != 0) {
        int a = card->flashTicks - 16;
        if (a < 0) {
            a = -a;
        }
        sprite.attr = (sprite.attr & ~0xc00) | 0x400;
        sprite.tile &= ~0xf000;
        G2x_SetBlendAlpha_((volatile unsigned short *)0x04001050, 0, 0x3f, a, 16 - a);
    }
    NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &sprite, 1);
}
