#include "game/ov002_banner.h"
#include <nitro/g2.h>

typedef unsigned int u32;
typedef unsigned short u16;
struct Mtx22 { int _[4]; };
struct F022b3020 { void *p0; int unk4; };
extern int Sound_PlayEffect(int sound, int slot, int value, int flags);
extern void func_0208b0f0(int matrix, int, int);
extern void MTX_Rot22_(int matrix, int, int);
extern void MTX_ScaleApply22(int *in, int *out, int, int);
extern void func_0208e2f4(volatile u16 *, int, int);
extern void G2x_SetBGyAffine_(u32, const struct Mtx22 *, int, int, int, int);
extern void Ov002_EnableDuelStatus(struct F022b3020 *status, void *enabled);
extern char data_ov002_022d0fb4[], data_ov002_022d0fc4[], data_ov002_022d0fd4[],
        data_ov002_022d0fe4[];
extern struct F022b3020 data_ov002_022d1af8;
extern short gSinCosTable[];

static inline void Init(int *m, int a, int b) {
    func_0208b0f0((int)m, a, b);
}

static inline void Rot(int *m, int a, int b) {
    MTX_Rot22_((int)m, a, b);
}

#define AFF(d,y) G2x_SetBGyAffine_((u32)(d), (const struct Mtx22 *)m,128,28,0,(y))
#define DISP(a,b) { \
    u32 bits = (*(volatile u32 *)(a) & 0x1f00) >> 8; \
    *(volatile u32 *)(a) = (*(volatile u32 *)(a) & ~0x1f00) | ((bits | (b)) << 8); \
}
#define HIDE(a) { \
    u32 bits = (*(volatile u32 *)(a) & 0x1f00) >> 8; \
    *(volatile u32 *)(a) = (*(volatile u32 *)(a) & ~0x1f00) | ((bits & ~12) << 8); \
}

void Ov002_AnimateOpeningBanner(Ov002Banner *banner) {
    int m[4];
    int frame;

    ++banner->step;
    Init(m, 4096, 4096);
    if (banner->step == 13) {
        Sound_PlayEffect(136, -1, 0, 1);
    }
    frame = banner->step;
    if (frame <= 1) {
        AFF(data_ov002_022d0fe4, 192);
    } else if (frame < 16) {
        int a = (unsigned short)((frame << 16) / 16) >> 4;
        int scale;
        MTX_Rot22_((u32)m, gSinCosTable[a * 2], gSinCosTable[a * 2 + 1]);
        scale = 65536 / (32 - frame);
        MTX_ScaleApply22(m, m, scale, scale);
        AFF(data_ov002_022d0fb4, -68);
        AFF(data_ov002_022d0fe4, -68);
        DISP(0x04000000, 4);
        DISP(0x04001000, 8);
    } else if (frame < 40) {
        int b;
        AFF(data_ov002_022d0fb4, -68);
        AFF(data_ov002_022d0fc4, -192);
        DISP(0x04000000, 4);
        AFF(data_ov002_022d0fd4, -192);
        AFF(data_ov002_022d0fe4, -68);
        DISP(0x04001000, 8);
        b = (frame - 16) / 2 - 16;
        func_0208e2f4((volatile u16 *)0x04000050, 51, b);
        func_0208e2f4((volatile u16 *)0x04001050, 51, b);
    } else if (frame <= 56) {
        int a = (frame - 40) * 2;
        int b = 32 - a;
        int y3 = (a * 96 + b * 324) / 32;
        int y1 = (a * 40 + b * - 188) / 32;
        int y0 = (a * 40 + b * 68) / 32;
        int y2 = (a * 96 + b * 68) / 32;
        AFF(data_ov002_022d0fb4, -y0);
        if (y1 + 256 < 192) {
            *(volatile u16 *)0x0400000e = (*(volatile u16 *)0x0400000e & 0x43) | 0x4700;
            AFF(data_ov002_022d0fc4, -(y1 + 256));
        } else if (y3 < 192) {
            *(volatile u16 *)0x0400000e = (*(volatile u16 *)0x0400000e & 0x43) | 0x4f04;
            AFF(data_ov002_022d0fc4, -y3);
        } else {
            AFF(data_ov002_022d0fc4, -192);
        }
        if (y3 - 256 >= - 56) {
            *(volatile u16 *)0x0400100c = (*(volatile u16 *)0x0400100c & 0x43) | 0x5f18;
            AFF(data_ov002_022d0fd4, -(y3 - 256));
        } else if (y1 >= - 56) {
            *(volatile u16 *)0x0400100c = (*(volatile u16 *)0x0400100c & 0x43) | 0x5e10;
            AFF(data_ov002_022d0fd4, -y1);
        } else {
            AFF(data_ov002_022d0fd4, -192);
        }
        AFF(data_ov002_022d0fe4, -y2);
        DISP(0x04000000, 12);
        DISP(0x04001000, 12);
        *(volatile u16 *)0x04000050 = 0;
        *(volatile u16 *)0x04001050 = 0;
    } else if (frame < 88) {
        int b = 16 - (frame - 56);
        if (b < 0) {
            return;
        }
        func_0208e2f4((volatile u16 *)0x04000050, 12, b);
        func_0208e2f4((volatile u16 *)0x04001050, 12, b);
    } else if (frame < 104) {
        int a = frame - 88;
        int b = 16 - a;
        G2x_SetBlendAlpha_((int *)0x04000050, 12, 63, b, a);
        G2x_SetBlendAlpha_((int *)0x04001050, 12, 63, b, a);
    } else {
        HIDE(0x04000000);
        HIDE(0x04001000);
        *(volatile u16 *)0x04000050 = 0;
        *(volatile u16 *)0x04001050 = 0;
        banner->mode = BANNER_NONE;
        Ov002_EnableDuelStatus(&data_ov002_022d1af8, (void *) 1);
    }
}
