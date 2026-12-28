#include "game/ov002_banner.h"
#include <nitro/g2.h>

typedef unsigned int u32;
typedef unsigned short u16;
struct Mtx22 { int _[4]; };

struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern void MTX_SetScale22_(int *matrix, int a, int b);
extern void MTX_Rot22_(int *matrix, int a, int b);
extern void MTX_ScaleApply22(int *in, int *out, int m01, int m23);
extern void G2x_SetPlaneBrightness(volatile u16 *, int, int);
extern void G2x_SetBGyAffine_(u32, const struct Mtx22 *, int, int, int, int);
extern void Ov002_StartDuelBannerMode(Ov002Banner *banner, unsigned int mode, int index);
extern const short gSinCosTable[];
extern char gOv002_MainBg2Transform[];
extern char gOv002_MainBg3Transform[];

void Ov002_AnimateRoundBanner(Ov002Banner *banner) {
    struct Mtx22 m;
    int frame, left, scale;

    switch (banner->step) {
    case 0:
        if (banner->timer == 0) {
            Sound_PlayEffect(0x8a, -1, 0, 1);
        }
        {
            int index;
            frame = banner->timer;
            left = 16 - frame;
            banner->timer++;
            scale = 0x1000 - left * 3072 / 16;
            index = ((u16)((frame << 16) / 8) >> 4) * 2;
            MTX_Rot22_((int *)&m, gSinCosTable[index], gSinCosTable[index + 1]);
        }
        MTX_ScaleApply22(m._, m._, scale, scale);
        G2x_SetBGyAffine_((u32)gOv002_MainBg2Transform, &m, 128, 20, 0, -56);
        G2x_SetBlendAlpha_((volatile unsigned short *)0x04000050, 4, 63, frame, left);
        {
            u32 bits = (*(volatile u32 *)0x04000000 & 0x1f00) >> 8;
            *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | ((bits | 4) <<
                    8);
        }
        if (banner->timer > 16) {
            banner->step++;
            banner->timer = 0;
        }
        break;
    case 1:
        frame = banner->timer++;
        G2x_SetPlaneBrightness((volatile u16 *)0x04000050, 4, 16 - (frame % 8) * 2);
        if (banner->timer >= 16) {
            banner->step++;
            banner->timer = 0;
        }
        break;
    case 2:
        frame =++ banner->timer;
        left = 16 - frame;
        scale = 0x1000 - left * 3072 / 16;
        MTX_SetScale22_((int *)&m, scale, scale);
        G2x_SetBGyAffine_((u32)gOv002_MainBg3Transform, &m, 128, 20, 0, -96);
        G2x_SetBlendAlpha_((volatile unsigned short *)0x04000050, 8, 63, frame, left);
        {
            u32 bits = (*(volatile u32 *)0x04000000 & 0x1f00) >> 8;
            *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | ((bits | 8) <<
                    8);
        }
        if (banner->timer >= 16) {
            banner->step++;
            banner->timer = 0;
        }
        break;
    case 3:
        frame = banner->timer++;
        G2x_SetPlaneBrightness((volatile u16 *)0x04000050, 8, 16 - (frame % 8) * 2);
        if (banner->timer >= 16) {
            banner->step++;
            banner->timer = 0;
        }
        break;
    case 4:
        if (++banner->timer >= 32) {
            banner->step++;
            banner->timer = 0;
        }
        break;
    case 5:
        frame =++ banner->timer;
        scale = (frame << 8) / 16;
        MTX_SetScale22_((int *)&m, 0x1000, 0x1000);
        G2x_SetBGyAffine_((u32)gOv002_MainBg2Transform, &m, 128, 20, scale, -56);
        G2x_SetBGyAffine_((u32)gOv002_MainBg3Transform, &m, 128, 20, -scale, -96);
        if (banner->timer >= 16) {
            banner->step++;
            banner->timer = 0;
        }
        break;
    case 6:
        Ov002_StartDuelBannerMode(banner, BANNER_OPENING, 0);
        break;
    }
}
