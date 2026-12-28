#include "../game/angle_tables.h"

#include "../game/ov002_status.h"
#include <nitro/g2.h>
#include <nnsys/g2d.h>

extern int gOv002_DuelInfo[];
extern unsigned char gOv002_DuelSpriteOamManager[];
extern int rand(void);
extern void MTX_SetScale22_(int *matrix, int a, int b);

void Ov002_DrawLifePointChange(Ov002StatusPanel *self, int side) {
    int digits[7];
    int matrix[4];
    Ov002StatusSprite sprite;
    int x, y, offset, scale, wave, n, i;

    if (self->changeTimer == 0 || self->changeMode == LIFE_SET_TOTAL || self->change[side] == 0) {
        return;
    }
    x = side == (gOv002_DuelInfo[1] ^ 1) ? 0xc0 : 0x40;
    y = self->changeMode == LIFE_BATTLE ? 0x50 : 0x30;
    scale = 0;
    wave = 0;
    if (self->changeTimer > 0x80) {
        offset = (self->changeTimer - 0x80) / 8;
        switch (self->changeMode) {
        case 0:
            y += offset / 2;
            break;
        case 1:
            scale = 1;
            break;
        case 2:
        case 4:
            x += rand() % 3 - 1;
            offset = 0;
            wave = 1;
            break;
        case 3:
            y -= offset / 2;
            break;
        }
        G2x_SetBlendAlpha_((volatile unsigned short *)0x04000050, 0, 0x3f, 16 - offset, offset);
    } else if (self->changeTimer == 0x80) {
        G2x_SetBlendAlpha_((volatile unsigned short *)0x04000050, 0, 0x3f, 16, 0);
    } else {
        offset = (0x80 - self->changeTimer) / 8;
        switch (self->changeMode) {
        case 0:
            y -= offset / 2;
            break;
        case 1:
        case 2:
        case 3:
        case 4:
            y += offset / 2;
            break;
        }
        G2x_SetBlendAlpha_((volatile unsigned short *)0x04000050, 0, 0x3f, 16 - offset, offset);
    }
    n = 0;
    offset = self->change[side] >= 0 ? self->change[side] : -self->change[side];
    do {
        digits[n++] = offset % 10;
        offset /= 10;
    } while (offset != 0);
    digits[n++] = 10 + (self->change[side] > 0);
    digits[n] = -1;
    sprite.tile = 0;
    sprite.attr = 0x8000a400;
    x += n * 16 / 2;
    for (i = 0; i < n; i++) {
        int t = self->changeTimer - 0xc0 + i * 12;
        x -= 16;
        if (t <= 0) {
            t = 0;
        }
        sprite.tile = (sprite.tile & ~0x3ff) | ((0x4780 + (digits[i] << 9)) / 32);
        sprite.attr &= 0xc1fffcff;
        if (scale) {
            int s;
            if (t > 64) {
                continue;
            }
            s = 0x1000 - (t * 0x1000 / 128);
            MTX_SetScale22_(matrix, s, s);
            sprite.attr = (sprite.attr & 0xfe00ff00) | ((y - 16) & 255) | (((x - 8) & 0x1ff) << 16);
            sprite.attr = (sprite.attr & 0xc1fffcff) | 0x300 |
                    (NNS_G2dEntryOamManagerAffine(gOv002_DuelSpriteOamManager, matrix) << 25);
        } else if (wave) {
            if (t > 64) {
                continue;
            }
            sprite.attr = (sprite.attr & 0xfe00ff00) | ((y - ((gSinCosTable[((t * 0x8000 / 64) >>
                    4) * 2] << 4) >> 12)) & 255) | ((x & 0x1ff) << 16);
        } else {
            sprite.attr = (sprite.attr & 0xfe00ff00) | (y & 255) | ((x & 0x1ff) << 16);
        }
        NNS_G2dEntryOamManagerOam(gOv002_DuelSpriteOamManager, &sprite, 1);
    }
}
