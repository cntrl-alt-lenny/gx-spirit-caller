#include "../game/ov002_view.h"
#include <nnsys/g2d.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct {
    union { u32 attr;
    struct { u32 y:8, rs:2, mode:2, rest:20; } bits; };
    u16 tile; u16 pad;
} Sprite;
extern char gSharedState[];
extern struct { int pad; unsigned pad0:3; unsigned mode:2; } gSave;
extern int data_ov002_022cd65c[];

extern char data_ov002_022d0eb8[];
extern int func_ov002_021ca618(int idx);

void Ov002_DrawDuelTimers(int unused0) {
    int digits[4];
    Sprite sprite;
    int baseX, baseY;
    int mode, offset, frames, seconds, minutes, blink;
    int i, x, y;

    if (*(int *)(gSharedState + 0xbb0) == 0) {
        return;
    }
    mode = gSave.mode;
    sprite.attr = 0x80000000;
    sprite.tile = 0xc10f;
    if (mode % 2 != 0) {
        baseX = 0;
        offset = 2;
    } else {
        baseX = 0xe0;
        offset = 9;
    }
    baseY = 40 - (mode / 2) * 16;
    frames = *(int *)(gSharedState + 0xbb4);
    seconds = frames / 60;
    if (frames <= 0 || *(int *)(gSharedState + 0xb88) == 2) {
        digits[0] = digits[1] = digits[2] = digits[3] = -1;
    } else {
        minutes = seconds / 60;
        digits[0] = minutes / 10;
        if (digits[0] == 0) {
            digits[0] = -1;
        }
        digits[1] = minutes % 10;
        digits[2] = (seconds % 60) / 10;
        digits[3] = (seconds % 60) % 10;
        if (seconds < 60 && (*(int *)(gSharedState + 0x38) & 8)) {
            blink = 1;
        } else {
            blink = 0;
        }
    }
    sprite.attr &= 0x3fff3fff;
    sprite.bits.mode = 0;
    sprite.tile = (sprite.tile & ~0xf000) | ((blink + 13) << 12);
    x = baseX + offset;
    y = baseY + 11;
    for (i = 0; i < 4; i++) {
        if (digits[i] >= 0) {
            sprite.tile = (sprite.tile & ~0x3ff) | ((digits[i] * 128 + 0x8980) / 128);
            sprite.attr = ((unsigned)((x + ((i >= 2 ? 1 : 0) << 1)) << 23) >> 7) | ((sprite.attr &
                    0xfe00ff00) | (y & 0xff));
            NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8, &sprite, 1);
        }
        x += 5;
    }
    frames = data_ov002_022d0e4c.clock;
    if (frames < 0) {
        frames = 0;
    }
    seconds = frames / 60;
    digits[0] = -1;
    digits[1] = (seconds / 60) % 10;
    digits[2] = (seconds % 60) / 10;
    digits[3] = (seconds % 60) % 10;
    blink = 0;
    if (func_ov002_021ca618(data_ov002_022cd65c[1]) != 0) {
        int mask;
        if (seconds < 60) {
            mask = 8;
        } else {
            mask = 0x20;
        }
        blink = (*(int *)(gSharedState + 0x38) & mask) > 0;
    }
    sprite.attr &= 0x3fff3fff;
    sprite.bits.mode = 0;
    sprite.tile = (sprite.tile & ~0xf000) | ((blink + 13) << 12);
    x = baseX + offset;
    y = baseY + 22;
    for (i = 0; i < 4; i++) {
        if (digits[i] >= 0) {
            sprite.tile = (sprite.tile & ~0x3ff) | ((digits[i] * 128 + 0x8980) / 128);
            sprite.attr = ((unsigned)((x + ((i >= 2 ? 1 : 0) << 1)) << 23) >> 7) | ((sprite.attr &
                    0xfe00ff00) | (y & 0xff));
            NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8, &sprite, 1);
        }
        x += 5;
    }
    sprite.tile = (sprite.tile & ~0x3ff) | 0x10f;
    sprite.attr = (sprite.attr & 0xfe00ff00) | (baseY & 0xff) | ((unsigned)(baseX << 23) >> 7);
    sprite.attr = ((sprite.attr & 0x3fff3fff) | 0x80000000) & ~0xc00;
    sprite.tile = (sprite.tile & ~0xf000) | 0xc000;
    NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8, &sprite, 1);
}
