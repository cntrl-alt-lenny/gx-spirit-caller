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
extern void func_0208b008(int matrix, int, int);
extern void G2x_SetBGyAffine_(u32, const struct Mtx22 *, int, int, int, int);
extern char data_ov002_022cbe74[];
extern char data_ov002_022d0ef4[];
extern char data_ov002_022d0f04[];
extern struct { int f0; u32 :3; u32 mode:2; u32 :27; } gSave;

void Ov002_StartNextTurnBanner(Ov002Banner *banner) {
    char path[32];
    Ov002BannerLoad load;

    struct Mtx22 m;
    int mode, x, y;
    GXS_SetGraphicsMode(5);
    *(volatile u16 *)0x0400100c &= ~3;
    *(volatile u16 *)0x0400100c = (*(volatile u16 *)0x0400100c & 0x43) | 0x5e10;
    MIi_CpuClearFast(0, G2S_GetBG2ScrPtr(), 0x800);
    *(volatile u16 *)0x0400100e &= ~3;
    *(volatile u16 *)0x0400100e = (*(volatile u16 *)0x0400100e & 0x43) | 0x5f18;
    MIi_CpuClearFast(0, G2S_GetBG3ScrPtr(), 0x800);
    OS_SPrintf(path, data_ov002_022cbe74, banner->index);
    GraphicsLoad_Init(&load);
    load.task = File_Load(path, 4, 0);
    load.bg = 7;
    load.unk8 = 0;
    load.offset = 0;
    load.enable = 1;
    load.bank = 7;
    load.unk10 = 0x200;
    GraphicsLoad_Run(&load);
    Task_Invoke(load.task);
    OS_SPrintf(path, data_ov002_022cbe74, 1 - banner->index);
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
    mode = (int)gSave.mode;
    x = mode % 2 ? -12 : 12;
    y = mode / 2 ? 72 : 88;
    func_0208b008((u32)&m, 0x1000, 0x1000);
    G2x_SetBGyAffine_((u32)data_ov002_022d0ef4, &m, 128, 16, -x, -y);
    {
        func_0208b008((int)&m, 0x2000, 0x2000);
        G2x_SetBGyAffine_((u32)data_ov002_022d0f04, &m, 128, 16, -x, -y);
    }
    Sound_PlayEffect(0x89, -1, 0, 1);
}
