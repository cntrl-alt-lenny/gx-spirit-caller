#include "../game/angle_tables.h"

#include "../game/ov002_duel.h"
#include "../game/ov002_markers.h"
#include <nitro/g2.h>
#include <nnsys/g2d.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct { int x,y; } Point;
typedef struct { u16 side:1, area:5, index:8, pad:2; } Bits;
typedef struct { u32 attr; u16 tile; u16 pad; } Sprite;
extern char gOv002_BoardOamManager[];
extern Ov002CardWord *Ov002_GetListCard(int index);
extern unsigned int Ov002_FindCard(unsigned int copy);
extern int Ov002_ScrollHandToCard(Ov002HandView *hand, int index);
extern int Ov002_IsHandIndexInView(Ov002HandView *hand, int index);
extern void Ov002_GetBoardPosition(Point *out, struct Ov002BoardEntries *board, int player, int area, int index);
extern void MTX_Rot22_(int *matrix, int a, int b);
extern void MTX_ScaleApply22(int *in, int *out, int m01, int m23);

void Ov002_DrawMaterialMarks(Ov002BoardMarkers *self) {
    int graveDrawn, i;
    int temp[4], scaled[4], matrix[4];
    Sprite sprite;
    Point hpos, pos, hp, p;
    Bits fading, location;
    int copy, packed, n, angle, scale;

    if (self->markCount == 0 && self->markFade == 0) {
        return;
    }
    sprite.attr = 0x80002100;
    sprite.tile = 0x155d;
    if (self->markFade != 0) {
        n = self->materialNumber;
        if (n >= 0) {
            Ov002CardWord *c = Ov002_GetListCard(n - 1);
            copy = (Ov002_GetListCard(n - 1))->index * 2 + c->player;
        } else {
            copy = self->copies[self->markCount];
        }
        packed = Ov002_FindCard(copy);
        fading.side = (u8)packed;
        fading.area = (u8)((u16)packed >> 8);
        fading.index = (u16)((u32)packed >> 16);
        if (fading.area == HAND) {
            Ov002_ScrollHandToCard(self->entries.hands + fading.side, fading.index);
        }
        Ov002_GetBoardPosition(&hp, &self->entries, fading.side, fading.area, fading.index);
        hpos = hp;
        n = self->markFade;
        scale = n < 16 ? n : 16;
        angle = (u16)(-(self->tick + (32 - n)) << 8) >> 4;
        MTX_Rot22_(temp, gSinCosTable[angle * 2], gSinCosTable[angle * 2 + 1]);
        n = (self->markFade << 10) / 32 + 0xc00;
        MTX_ScaleApply22(temp, scaled, n, n);
        sprite.attr = (sprite.attr & 0xfe00ff00) | ((hpos.y - 32) & 255) | (((hpos.x - 32) & 511) <<
                16);
        sprite.tile = (sprite.tile & ~0xf000) | 0x1000;
        sprite.attr = (sprite.attr & ~0xc00) | 0x400;
        n = NNS_G2dEntryOamManagerAffine(gOv002_BoardOamManager, scaled);
        sprite.attr = (sprite.attr & 0xc1fffcff) | 0x300 | (n << 25);
        G2x_SetBlendAlpha_((volatile unsigned short *)0x04001050, 0, 63, scale, 16 - scale);
        NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &sprite, 1);
    }
    angle = (u16)(-self->tick << 8) >> 4;
    MTX_Rot22_(matrix, gSinCosTable[angle * 2], gSinCosTable[angle * 2 + 1]);
    n = NNS_G2dEntryOamManagerAffine(gOv002_BoardOamManager, matrix);
    sprite.attr = (sprite.attr & 0xc1fffcff) | 0x100 | (n << 25);
    sprite.attr &= ~0xc00;
    sprite.tile = (sprite.tile & ~0xf000) | 0x1000;
    graveDrawn = 0;
    for (i = 0; i < self->shownCount; i++) {
        if (self->materialNumber >= 0) {
            if ((Ov002_GetListCard(i))->marked) {
                continue;
            }
            {
                Ov002CardWord *c = Ov002_GetListCard(i);
                copy = (Ov002_GetListCard(i))->index * 2 + c->player;
            }
        } else {
            copy = self->copies[i];
        }
        packed = Ov002_FindCard(copy);
        location.side = (u8)packed;
        location.area = (u8)((u16)packed >> 8);
        location.index = (u16)((u32)packed >> 16);
        if (location.area == GRAVE) {
            if (graveDrawn != 0) {
                continue;
            }
            graveDrawn = 1;
        }
        if (location.area == HAND && Ov002_IsHandIndexInView(self->entries.hands + location.side,
                location.index) == 0) {
            continue;
        }
        Ov002_GetBoardPosition(&p, &self->entries, location.side, location.area, location.index);
        pos = p;
        sprite.attr = (sprite.attr & 0xfe00ff00) | ((pos.y - 16) & 255) | (((pos.x - 16) & 511) <<
                16);
        NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &sprite, 1);
    }
}
