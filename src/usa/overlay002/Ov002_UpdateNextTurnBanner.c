#include "game/ov002_banner.h"
#include <nitro/g2.h>

typedef unsigned int u32;
typedef unsigned short u16;
struct Mtx22 { int _[4]; };
extern void func_0208b008(int matrix, int, int);
extern void G2x_SetBGyAffine_(u32, const struct Mtx22 *, int, int, int, int);
extern char data_ov002_022d0ef4[];
extern char data_ov002_022d0f04[];
extern struct { int f0; u32 :3; u32 mode:2; u32 :27; } gSave;

void Ov002_UpdateNextTurnBanner(Ov002Banner *banner) {
    struct Mtx22 bg2Matrix, bg3Matrix;
    int mode, x, y;
    u32 bits;

    mode = (int)gSave.mode;
    x = mode % 2 ? -12 : 12;
    y = mode / 2 ? 72 : 88;
    ++banner->step;
    bits = ((*(volatile u32 *)0x04001000 & 0x1f00) >> 8) & ~12;
    if (banner->step < 8) {
        int scale = ((8 - banner->step) << 12) / 8;
        func_0208b008((int)&bg2Matrix, 0x1000, 0x1000);
        func_0208b008((int)&bg3Matrix, 0x1000 + scale, 0x1000 + scale);
        G2x_SetBlendAlpha_((int *)0x04001050, 8, 63, banner->step * 2, 16 - banner->step * 2);
        *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~0x1f00) | ((bits | 8) << 8);
    } else if (banner->step < 16) {
        func_0208b008((int)&bg2Matrix, 0x1000, 0x1000);
        func_0208b008((int)&bg3Matrix, 0x1000, 0x1000);
        *(volatile u16 *)0x04001050 = 0;
        *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~0x1f00) | ((bits | 8) << 8);
    } else if (banner->step < 32) {
        int elapsed;
        func_0208b008((int)&bg2Matrix, 0x1000, 0x1000);
        func_0208b008((int)&bg3Matrix, 0x1000, 0x1000);
        elapsed = banner->step - 16;
        G2x_SetBlendAlpha_((int *)0x04001050, 4, 63, elapsed, 16 - elapsed);
        *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~0x1f00) | ((bits | 12) << 8);
    } else if (banner->step < 40) {
        func_0208b008((int)&bg2Matrix, 0x1000, 0x1000);
        func_0208b008((int)&bg3Matrix, 0x1000, 0x1000);
        *(volatile u16 *)0x04001050 = 0;
        *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~0x1f00) | ((bits | 4) << 8);
    } else if (banner->step < 48) {
        int scale = ((banner->step - 40) << 12) / 8;
        int left;
        func_0208b008((int)&bg2Matrix, 0x1000 + scale, 0x1000 + scale);
        func_0208b008((int)&bg3Matrix, 0x1000, 0x1000);
        left = 16 - (banner->step - 40) * 2;
        G2x_SetBlendAlpha_((int *)0x04001050, 4, 63, left, 16 - left);
        *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~0x1f00) | ((bits | 4) << 8);
    } else {
        func_0208b008((int)&bg2Matrix, 0x1000, 0x1000);
        func_0208b008((int)&bg3Matrix, 0x1000, 0x1000);
        *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~0x1f00) | (bits << 8);
        banner->mode = BANNER_NONE;
    }
    G2x_SetBGyAffine_((u32)data_ov002_022d0ef4, &bg2Matrix, 128, 16, -x, -y);
    G2x_SetBGyAffine_((u32)data_ov002_022d0f04, &bg3Matrix, 128, 16, -x, -y);
}
