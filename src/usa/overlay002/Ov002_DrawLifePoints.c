#include "../game/ov002_duel_info.h"
#include "../game/ov002_oam.h"
#include "../game/ov002_status.h"
#include <nnsys/g2d.h>

void Ov002_DrawLifePoints(Ov002StatusPanel *self, int side) {
    int digits[5];
    Ov002StatusSprite digit, icon, bar;
    int y, x, value, i, cursor, n, reverse;

    x = side == (gOv002_DuelInfo.localPlayer ^ 1) ? 0xa8 : 0x33;
    y = (4 - self->slide) * - 3;
    value = self->lifePoints[side];
    if (value >= 99999) {
        value = 99999;
    }
    n = 0;
    do {
        digits[n++] = value % 10;
        value /= 10;
    } while (value != 0);
    cursor = x + 0x13 + n * 7 / 2;
    digit.attr = 0x2000;
    digit.tile = 0;
    for (i = 0; i < n; i++) {
        cursor -= 7;
        digit.attr = (digit.attr & 0xfe00ff00) | ((y + 1) & 0xff) | ((cursor & 0x1ff) << 16);
        digit.tile = (digit.tile & ~0x3ff) | ((0x2400 + (digits[i] << 6)) / 32);
        NNS_G2dEntryOamManagerOam(&gOv002_DuelSpriteOamManager, &digit, 1);
    }
    icon.attr = ((x & 0x1ff) << 16) | ((y & 0xff) | 0x40002000);
    if (side == (gOv002_DuelInfo.localPlayer ^ 1)) {
        reverse = 1;
    } else {
        reverse = 0;
    }
    icon.tile = (0x2700 + reverse * 0x180) / 32;
    NNS_G2dEntryOamManagerOam(&gOv002_DuelSpriteOamManager, &icon, 1);
    icon.attr = (icon.attr & 0xfe00ff00) | (y & 0xff) | (((x + 15) & 0x1ff) << 16);
    NNS_G2dEntryOamManagerOam(&gOv002_DuelSpriteOamManager, &icon, 1);
    icon.attr = (icon.attr & 0xfe00ff00) | (y & 0xff) | (((x + 21) & 0x1ff) << 16);
    icon.attr = (icon.attr & 0xc1fffcff) | 0x10000000;
    NNS_G2dEntryOamManagerOam(&gOv002_DuelSpriteOamManager, &icon, 1);
    cursor = 0x58;
    n = self->lifePoints[side];
    if (n >= 8000) {
        n = 8000;
    }
    n = (n + 99) / 100;
    reverse = side == (gOv002_DuelInfo.localPlayer ^ 1);
    bar.attr = 0x6000;
    bar.tile = (0x2680 + reverse * 0x180) / 32;
    y += reverse * 4;
    if (side == (gOv002_DuelInfo.localPlayer ^ 1)) {
        cursor += 0x50;
        while (n > 0) {
            cursor -= 16;
            if (n < 16) {
                cursor += 16 - n;
            }
            bar.attr = (bar.attr & 0xfe00ff00) | (y & 0xff) | ((cursor & 0x1ff) << 16);
            NNS_G2dEntryOamManagerOam(&gOv002_DuelSpriteOamManager, &bar, 1);
            n -= 16;
        }
    } else {
        while (n > 0) {
            if (n < 16) {
                cursor -= 16 - n;
            }
            bar.attr = (bar.attr & 0xfe00ff00) | (y & 0xff) | ((cursor & 0x1ff) << 16);
            NNS_G2dEntryOamManagerOam(&gOv002_DuelSpriteOamManager, &bar, 1);
            n -= 16;
            cursor += 16;
        }
    }
}
