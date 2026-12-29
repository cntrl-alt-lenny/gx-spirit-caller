#include "../game/ov002_view.h"
#include "game/ov002_banner.h"
#include <nitro/g2.h>

typedef unsigned int u32;
typedef unsigned short u16;
struct Mtx22 { int _[4]; };
extern void MTX_SetScale22_(int *matrix, int a, int b);
extern void G2x_SetPlaneBrightness(volatile u16 *, int, int);
extern void G2x_SetBGyAffine_(u32, const struct Mtx22 *, int, int, int, int);
extern void Ov002_PhaseDisplayStub(void *unused0, int unused1);
extern char gOv002_SubBg3Transform[];
extern Ov002BoardView gOv002_BoardView;
extern struct { int f0; u32 :3; u32 mode:2; u32 :27; } gSave;

void Ov002_UpdatePhaseBanner(Ov002Banner *banner) {
    struct Mtx22 m;
    int mode, x, y;

    mode = (int)gSave.mode;
    x = mode % 2 ? -12 : 12;
    y = mode / 2 ? 72 : 88;
    if (banner->step < 16) {
        int left, scale;
        u32 bits = (*(volatile u32 *)0x04001000 & 0x1f00) >> 8;
        *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~0x1f00) | ((bits | 8) << 8);
        left = 16 -++ banner->step;
        scale = 0x1000 - (left << 10) / 8;
        G2x_SetBlendAlpha_((volatile unsigned short *)0x04001050, 8, 63, banner->step, left);
        MTX_SetScale22_((int *)&m, scale, scale);
        G2x_SetBGyAffine_((u32)gOv002_SubBg3Transform, &m, 128, 16, -x, -y);
        banner->timer = 0;
    } else if (banner->step == 16) {
        if (banner->timer == 0) {
            MTX_SetScale22_((int *)&m, 0x1000, 0x1000);
            G2x_SetBGyAffine_((u32)gOv002_SubBg3Transform, &m, 128, 16, -x, -y);
            *(volatile u16 *)0x0400100e &= ~3;
        }
        ++banner->timer;
        if (banner->index != 3) {
            banner->step += banner->timer >= 16;
            *(volatile u16 *)0x04001050 = 0;
        } else {
            banner->step += banner->timer >= 32;
            if (banner->timer <= 16) {
                G2x_SetPlaneBrightness((volatile u16 *)0x04001050, 8, 16 - banner->timer);
            }
        }
    } else if (banner->step < 24) {
        int left;
        left = (24 -++ banner->step) * 2;
        G2x_SetBlendAlpha_((volatile unsigned short *)0x04001050, 8, 63, left, 16 - left);
    } else {
        u32 bits = (*(volatile u32 *)0x04001000 & 0x1f00) >> 8;
        *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~0x1f00) | ((bits & ~8) << 8);
        *(volatile u16 *)0x04001050 = 0;
        Ov002_PhaseDisplayStub(&gOv002_BoardView, banner->index);
        banner->mode = BANNER_NONE;
    }
}
