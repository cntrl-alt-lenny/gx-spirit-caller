#include "../game/ov002_status.h"
#include <nnsys/g2d.h>

typedef unsigned short u16;
typedef unsigned int u32;
extern char gOv002_DuelSpriteOamManager[];
extern void G2x_SetPlaneBrightness(volatile u16 *reg, int planes, int brightness);

void Ov002_DrawResultBanner(Ov002StatusPanel *status) {
    Ov002StatusSprite sprite;
    int offset, row, col, tile, x, y;

    if (status->enabled == 0 || status->resultBanner == 0) {
        return;
    }
    sprite.attr = 0x8000a000;
    offset = 0;
    sprite.tile = 0;
    if (status->resultBanner < 32) {
        offset = (32 - status->resultBanner) * 124 / 32;
        *(volatile u16 *)0x04000040 = 511;
        *(volatile u16 *)0x04000044 = 0x447c;
    } else if (status->visible != 0) {
        if (status->resultBanner < 48) {
            int amount = (48 - status->resultBanner) * 2;
            *(volatile u16 *)0x04000048 = (*(volatile u16 *)0x04000048 & ~63) | 63;
            *(volatile u16 *)0x0400004a = (*(volatile u16 *)0x0400004a & ~63) | 31;
            *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0xe000) | 0x2000;
            *(volatile u16 *)0x04000040 = 511;
            *(volatile u16 *)0x04000044 = 0x447c;
            G2x_SetPlaneBrightness((volatile u16 *)0x04000050, 16, amount % 16);
        } else if (status->resultBanner < 64) {
            int a = ((status->resultBanner - 48) * 64 / 16) / 2;
            *(volatile u16 *)0x04000040 = 511;
            *(volatile u16 *)0x04000044 = (((96 - a) << 8) & 0xff00) | ((96 + a) & 255);
            G2x_SetPlaneBrightness((volatile u16 *)0x04000050, 1, -12);
            *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0xe000) | 0x2000;
        } else {
            *(volatile u16 *)0x04000040 = 511;
            *(volatile u16 *)0x04000044 = 0x4080;
            G2x_SetPlaneBrightness((volatile u16 *)0x04000050, 1, -12);
            *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0xe000) | 0x2000;
        }
    }
    for (row = 0, tile = 0x4780, x = 32; row < 12; row++, tile += 0x380, x += 16) {
        for (col = 0; col < 2; col++) {
            sprite.tile = (sprite.tile & ~0x3ff) | ((tile + col * 0x180) / 32);
            sprite.attr = (sprite.attr & 0xfe00ff00) | ((68 + col * 24 + ((row & 1) ? offset :
                    -offset)) & 255) | ((x & 511) << 16);
            NNS_G2dEntryOamManagerOam(gOv002_DuelSpriteOamManager, &sprite, 1);
        }
    }
    status->resultBanner += 2;
}
