#include "game/ov002_status.h"
#include <nnsys/g2d.h>

typedef unsigned int u32;
typedef unsigned short u16;
extern char gSharedState[], data_ov002_022d016c[], data_ov002_022d0f7c[];
extern int data_ov002_022cd73c[];
extern int func_020a991c(void);

void Ov002_DrawPortraitsAndTurn(Ov002StatusPanel *status) {
    Ov002StatusSprite sprite, extra;
    int i, x, tile, pos, cursor, n;

    void *queue;
    sprite.attr = 0xc0002000;
    sprite.tile = 0x400;
    for (i = 0; i < 2; i++) {
        if (i == (data_ov002_022cd73c[1] ^ 1)) {
            x = (4 - status->slide) * 16 + 0xcf;
            tile = 0xa0;
        } else {
            int enabled;
            x = 1 - ((4 - status->slide) << 4);
            tile = 0x20;
            enabled = 1;
            if (*(int *)(gSharedState + 0xb88) != 1 && *(int *)(gSharedState + 0xb88) != 2) {
                enabled = 0;
            }
            if (enabled) {
                extra.attr = 0x40002001 | ((x & 511) << 16);
                extra.tile = 0x19c;
                NNS_G2dEntryOamManagerOam(data_ov002_022d0f7c, &extra, 1);
            }
        }
        if (status->changeTimer > 128 && status->change[i] != 0 && (status->changeMode == 1 ||
                (unsigned int)status->changeMode == 2)) {
            x += func_020a991c() % 5 - 2;
        }
        sprite.attr = ((x & 511) << 16) | ((sprite.attr & 0xfe00ff00) | 1);
        sprite.tile = (sprite.tile & ~0x3ff) | tile;
        NNS_G2dEntryOamManagerOam(data_ov002_022d0f7c, &sprite, 1);
    }
    if (status->turnPlayer < 0) {
        return;
    }
    if ((status->playerScale > 128) ^ (status->turnPlayer == (data_ov002_022cd73c[1] ^ 1))) {
        int a = status->playerScale - 128;
        if (a < 0) {
            a = -a;
        }
        {
            int b = (4 - status->slide) * 16 + 0xce;
            pos = b + (64 - a / 2);
        }
    } else {
        int a = status->playerScale - 128;
        if (a < 0) {
            a = -a;
        }
        pos = -(((4 - status->slide) << 4) + (64 - a / 2));
    }
    cursor = pos;
    n = *(unsigned int *)(data_ov002_022d016c + 0xcf0) + 1;
    if ((unsigned int)n >= 99) {
        n = 99;
    }
    sprite.attr = 0x2000;
    sprite.tile = 0x400;
    cursor -= 15;
    if (n != 0) {
        queue = data_ov002_022d0f7c;
        do {
            int t = 0x2400 + (n % 10) * 64;
            sprite.attr = (((cursor + 40) & 511) << 16) | ((sprite.attr & 0xfe00ff00) | 0x2a);
            sprite.tile = (sprite.tile & ~0x3ff) | (t / 32);
            NNS_G2dEntryOamManagerOam(queue, &sprite, 1);
            cursor -= 7;
            n /= 10;
        } while (n != 0);
    }
    sprite.attr = (sprite.attr & 0x3fff3fff) | 0xc0004000;
    sprite.tile = (sprite.tile & ~0xf000) | 0xf000;
    sprite.attr &= ~0xc00;
    sprite.attr &= ~0x2000;
    sprite.tile &= ~0x3ff;
    sprite.attr = (sprite.attr & 0xfe00ff00) | 0x12 | ((pos & 511) << 16);
    NNS_G2dEntryOamManagerOam(data_ov002_022d0f7c, &sprite, 1);
    sprite.attr = (sprite.attr & 0xfe00ff00) | ((pos & 511) << 16);
    NNS_G2dEntryOamManagerOam(data_ov002_022d0f7c, &sprite, 1);
    if ((status->playerScale > 128) ^ (status->turnPlayer == data_ov002_022cd73c[1])) {
        *(u16 *)0x050003fe = 0x7a6e;
        *(u16 *)0x050003fc = 0x69c9;
    } else {
        *(u16 *)0x050003fe = 0x459e;
        *(u16 *)0x050003fc = 0x3519;
    }
}
