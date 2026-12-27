#include "game/ov002_banner.h"
#include <nitro/g2.h>
#include <nitro/gx.h>
#include <nitro/mi.h>
#include <nitro/os_format.h>

typedef unsigned int u32;
typedef unsigned short u16;

struct Mtx22 { int _[4]; };
extern int GraphicsLoad_Init(Ov002BannerLoad *load);
extern int GraphicsLoad_Run(Ov002BannerLoad *load);
extern void *File_Load(void *path, int alignment, int group);
extern void Task_Invoke(void *block);
extern int Sound_PlayEffect(int sound, int slot, int value, int flags);
extern void func_0208b008(struct Mtx22 *matrix, int, int);
extern void G2x_SetBGyAffine_(u32, const struct Mtx22 *, int, int, int, int);
extern char *data_ov002_022cbd1c[];
extern char data_ov002_022cbe5c[];
extern struct { int f0; u32 :3; u32 mode:2; u32 :27; } gSave;

void Ov002_StartPhaseBanner(Ov002Banner *banner) {
    char path[32];
    Ov002BannerLoad load;

    struct Mtx22 m;
    int mode, x, y;
    GXS_SetGraphicsMode(5);
    *(volatile u16 *)0x0400100e &= ~3;
    *(volatile u16 *)0x0400100e = (*(volatile u16 *)0x0400100e & 0x43) | 0x5f18;
    MIi_CpuClearFast(0, G2S_GetBG3ScrPtr(), 0x800);
    OS_SPrintf(path, data_ov002_022cbe5c, data_ov002_022cbd1c[banner->index]);
    GraphicsLoad_Init(&load);
    load.task = File_Load(path, 4, 0);
    load.bg = 8;
    load.unk8 = 0;
    load.offset = 0;
    load.enable = 1;
    load.bank = 7;
    load.unk10 = 0x200;
    GraphicsLoad_Run(&load);
    Task_Invoke(load.task);
    if (banner->index == 3) {
        Sound_PlayEffect(0x87, -1, 0, 1);
    }
    mode = (int)gSave.mode;
    x = mode % 2 ? -12 : 12;
    y = mode / 2 ? 72 : 88;
    func_0208b008(&m, 0xc00, 0xc00);
    G2x_SetBGyAffine_(0x04001030, &m, 128, 16, -x, -y);
    G2x_SetBlendAlpha_((int *)0x04001050, 8, 63, 0, 16);
    {
        u32 bits = (*(volatile u32 *)0x04001000 & 0x1f00) >> 8;
        *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~0x1f00) | ((bits | 8) << 8);
    }
}
