#include "game/ov002_banner.h"
#include <nitro/fx_mtx.h>
#include <nitro/types.h>
#include <nitro/g2.h>
#include <nitro/gx.h>
#include <nitro/mi.h>

extern int GraphicsLoad_Init(Ov002BannerLoad *load);
extern int GraphicsLoad_Run(Ov002BannerLoad *load);
extern void *File_Load(void *path, int alignment, int group);
extern void Task_Invoke(void *block);
extern int Sound_PlayEffect(int sound, int slot, int value, int flags);
extern int func_0208cf58(void);
extern int func_0208cf44(void);
extern void func_0208b0f0(int matrix, int, int);
extern void G2x_SetBGyAffine_(u32, const struct Mtx22 *, fx32, fx32, fx32, fx32);
extern char data_ov002_022d1af8[];
extern void Ov002_SetDuelStatusVisible(char *status, int visible);
extern char data_ov002_022cbf84[];
extern char data_ov002_022cbfa0[];
extern char data_ov002_022cbfbc[];
extern char data_ov002_022cbfd4[];
extern char data_ov002_022d0fb4[], data_ov002_022d0fd4[];
#define H(a) (*(volatile unsigned short *)(a))
#define W(a) (*(volatile unsigned int *)(a))
void Ov002_UpdateDuelNotice(Ov002Banner *banner) {
    void *file;
    int height = 0;
    int bothScreens = 0;

    struct Mtx22 matrix;
    Ov002BannerLoad load;
    int alpha, remaining, half, y, scale;
    unsigned int planes;
    file = 0;
    switch (banner->mode) {
    case BANNER_SURRENDER:
        file = data_ov002_022cbf84;
        height = 48;
        break;
    case BANNER_TIME_0:
        file = data_ov002_022cbfa0;
        height = 40;
        break;
    case BANNER_TIME_1:
        file = data_ov002_022cbfbc;
        bothScreens = 1;
        height = 40;
        break;
    case BANNER_TIME_2:
        file = data_ov002_022cbfd4;
        bothScreens = 1;
        height = 40;
        break;
    }
    switch (banner->step) {
    case 0:
        if (++banner->timer < 4) {
            return;
        }
        banner->step++;
        banner->timer = 0;
        break;
    case 1:
        func_0208cf58();
        func_0208cf44();
        GX_SetBankForBG(0x60);
        GX_SetGraphicsMode(1, 5, 1);
        H(0x0400000c) &= ~3;
        H(0x0400000c) = (H(0x0400000c) & 0x43) | 0x4700;
        MIi_CpuClearFast(0, G2_GetBG2ScrPtr(), 0x800);
        MIi_CpuClearFast(0, G2_GetBG2CharPtr(), 0x40);
        if (bothScreens) {
            GXS_SetGraphicsMode(5);
            H(0x0400100c) &= ~3;
            H(0x0400100c) = (H(0x0400100c) & 0x43) | 0x5e10;
            MIi_CpuClearFast(0, G2S_GetBG2ScrPtr(), 0x800);
            MIi_CpuClearFast(0, G2S_GetBG2CharPtr(), 0x40);
        }
        GraphicsLoad_Init(&load);
        load.task = File_Load(file, 4, 0);
        load.bg = 2;
        load.unk8 = 0;
        load.offset = 0x40;
        load.enable = 0;
        load.unk10 = 0;
        GraphicsLoad_Run(&load);
        if (bothScreens) {
            load.bg = 7;
            load.enable = 1;
            load.bank = 7;
            load.unk10 = 0x200;
            GraphicsLoad_Run(&load);
        }
        Task_Invoke(load.task);
        func_0208b0f0((int)&matrix, 0xc00, 0xc00);
        half = height / 2;
        y = -(0x60 - half);
        G2x_SetBGyAffine_((u32)data_ov002_022d0fb4, &matrix, 0x80, half, 0, y);
        H(0x04000050) = 0;
        if (bothScreens) {
            G2x_SetBGyAffine_((u32)data_ov002_022d0fd4, &matrix, 0x80, half, 0, y);
            H(0x04001050) = 0;
        }
        banner->step++;
        banner->timer = 0;
        switch (banner->mode) {
        case BANNER_TIME_0:
            Sound_PlayEffect(0x8b, -1, 0, 1);
            break;
        case BANNER_SURRENDER:
            Sound_PlayEffect(0x8d, -1, 0, 1);
            break;
        case BANNER_TIME_1:
        case BANNER_TIME_2:
            Sound_PlayEffect(0x8c, -1, 0, 1);
            break;
        }
        break;
    case 2:
        alpha = banner->timer + 1;
        remaining = 16 - alpha;
        scale = 0x1000 - (remaining << 11) / 16;
        banner->timer = alpha;
        func_0208b0f0((int)&matrix, scale, scale);
        half = height / 2;
        y = -(0x60 - half);
        G2x_SetBGyAffine_((u32)data_ov002_022d0fb4, &matrix, 0x80, half, 0, y);
        G2x_SetBlendAlpha_((int *)0x04000050, 4, 0x3f, alpha, remaining);
        planes = (W(0x04000000) & 0x1f00) >> 8;
        W(0x04000000) = (W(0x04000000) & ~0x1f00) | ((planes | 4) << 8);
        if (bothScreens) {
            G2x_SetBGyAffine_((u32)data_ov002_022d0fd4, &matrix, 0x80, half, 0, y);
            G2x_SetBlendAlpha_((int *)0x04001050, 4, 0x3f, alpha, remaining);
            planes = (W(0x04001000) & 0x1f00) >> 8;
            W(0x04001000) = (W(0x04001000) & ~0x1f00) | ((planes | 4) << 8);
        }
        if (banner->timer < 16) {
            return;
        }
        banner->step++;
        banner->timer = 0;
        break;
    case 3:
        if (++banner->timer < 100) {
            return;
        }
        banner->step++;
        banner->timer = 0;
        break;
    case 4:
        banner->timer++;
        alpha = 16 - banner->timer;
        remaining = 16 - alpha;
        G2x_SetBlendAlpha_((int *)0x04000050, 4, 0x3f, alpha, remaining);
        if (bothScreens) {
            G2x_SetBlendAlpha_((int *)0x04001050, 4, 0x3f, alpha, remaining);
        }
        if (banner->timer < 16) {
            return;
        }
        banner->step++;
        banner->timer = 0;
        break;
    case 5:
        planes = (W(0x04000000) & 0x1f00) >> 8;
        W(0x04000000) = (W(0x04000000) & ~0x1f00) | ((planes & ~4) << 8);
        H(0x04000050) = 0;
        if (bothScreens) {
            planes = (W(0x04001000) & 0x1f00) >> 8;
            W(0x04001000) = (W(0x04001000) & ~0x1f00) | ((planes & ~4) << 8);
            H(0x04001050) = 0;
        }
        Ov002_SetDuelStatusVisible(data_ov002_022d1af8, 1);
        banner->mode = BANNER_NONE;
        break;
    }
}
