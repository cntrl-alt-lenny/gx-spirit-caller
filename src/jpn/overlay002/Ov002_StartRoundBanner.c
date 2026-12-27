#include "game/ov002_banner.h"
#include <nitro/g2.h>
#include <nitro/gx.h>
#include <nitro/mi.h>
#include <nitro/os_format.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct {
    void *task;
    int unk4, unk8, offset;
    short paletteOffset, unk12;
    u16 flags, unk16;
    u32 bankFlags;
    u32 a:8, b:8;
    char pad[8];
} Obj;
struct Mtx22 { int _[4]; };
extern int GraphicsLoad_Init(Obj *load);
extern int GraphicsLoad_Run(Obj *load);
extern void *File_Load(void *path, int alignment, int group);
extern void Task_Invoke(void *block);
extern void func_0208b008(int matrix, int, int);
extern int func_0208ce5c(void);
extern int func_0208ce70(void);
extern void G2x_SetBGyAffine_(u32, const struct Mtx22 *, int, int, int, int);
extern void Ov002_StartDuelBannerMode(int *banner, unsigned int mode, int index);
extern signed char data_ov002_022cbd80[], data_ov002_022cbd98[], data_ov002_022cbdb0[],
        data_ov002_022cbdc8[];
extern char data_ov002_022d0ed4[], data_ov002_022d0ee4[];
extern struct { char pad[0xb88]; int mode; int fB8c; int index; } gSharedState;
typedef enum { MODE_FALSE, MODE_TRUE } ModeBool;

static inline int IsSpecialMode(int mode) {
    return mode == 1 || mode == 2;
}

void Ov002_StartRoundBanner(Ov002Banner *banner) {
    signed char path[32];
    Obj load;

    struct Mtx22 m;
    void *bg2File, *bg3File;
    if (gSharedState.mode == 2) {
        bg2File = File_Load(data_ov002_022cbd80, 4, 0);
        bg3File = File_Load(data_ov002_022cbd98, 4, 0);
    } else if ((ModeBool)IsSpecialMode(gSharedState.mode)) {
        bg2File = File_Load(data_ov002_022cbdb0, 4, 0);
        OS_SPrintf(path, data_ov002_022cbdc8, gSharedState.index + 1);
        bg3File = File_Load(path, 4, 0);
    } else {
        Ov002_StartDuelBannerMode(&banner->mode, BANNER_OPENING, 0);
        return;
    }
    func_0208ce70();
    func_0208ce5c();
    GX_SetBankForBG(0x60);
    GX_SetGraphicsMode(1, 5, 1);
    *(volatile u16 *)0x0400000c = (*(volatile u16 *)0x0400000c & ~3) | 1;
    *(volatile u16 *)0x0400000c = (*(volatile u16 *)0x0400000c & 0x43) | 0x4700;
    MIi_CpuClearFast(0, G2_GetBG2ScrPtr(), 0x800);
    *(volatile u16 *)0x0400000e &= ~3;
    *(volatile u16 *)0x0400000e = (*(volatile u16 *)0x0400000e & 0x43) | 0x4f04;
    MIi_CpuClearFast(0, G2_GetBG3ScrPtr(), 0x800);
    GraphicsLoad_Init(&load);
    load.task = bg2File;
    load.flags = (load.flags & ~0xf) | 2;
    load.unk8 = 0;
    load.offset = 0;
    load.paletteOffset = 0;
    GraphicsLoad_Run(&load);
    GraphicsLoad_Init(&load);
    load.task = bg3File;
    load.flags = (load.flags & ~0xf) | 3;
    load.unk8 = 0;
    load.offset = 0;
    load.paletteOffset = -1;
    GraphicsLoad_Run(&load);
    Task_Invoke(bg2File);
    Task_Invoke(bg3File);
    *(u16 *)0x05000000 = 0;
    {
        u32 display = *(volatile u32 *)0x04000000 & ~0x1f00;
        *(volatile u32 *)0x04000000 = display;
    }
    func_0208b008((int)&m, 0x800, 0x800);
    G2x_SetBGyAffine_((u32)data_ov002_022d0ed4, &m, 128, 20, 0, -56);
    G2x_SetBGyAffine_((u32)data_ov002_022d0ee4, &m, 128, 20, 0, -96);
}
