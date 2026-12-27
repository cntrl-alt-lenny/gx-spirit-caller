#include "game/ov002_banner.h"
#include "game/ov002_screen.h"
#include <nitro/g2.h>
#include <nitro/gx.h>
#include <nitro/mi.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct {
    void *task;
    int unk4, unk8, offset;
    short paletteOffset, unk12;
    u16 flags;
    u16 unk16;
    u32 bankFlags;
    u32 a : 8, b : 8;
    char pad[8];
} Obj;
extern int Duel_IsShadowDuel(void);
extern void *File_Load(void *path, int alignment, int group);
extern int GraphicsLoad_Init(Obj *load);
extern int GraphicsLoad_Run(Obj *load);
extern void Task_Invoke(void *block);
extern int func_0208ce70(void);
extern int func_0208ce5c(void);
extern void func_0208e2f4(u16 *, int, int);
extern int Ov002_StartDuelEffect(void *effects, int mode, int);
extern char data_ov002_022cbde4[], data_ov002_022cbe04[];
extern char data_ov002_022cbe24[], data_ov002_022cbe40[];
extern char data_ov002_022d1a9c[];

void Ov002_StartOpeningBanner(void) {
    Obj mainLoad, subLoad;

    void *firstFile, *secondFile;
    u32 flags, bank;
    if (Duel_IsShadowDuel()) {
        firstFile = File_Load(data_ov002_022cbde4, 4, 0);
        secondFile = File_Load(data_ov002_022cbe04, 4, 0);
    } else {
        firstFile = File_Load(data_ov002_022cbe24, 4, 0);
        secondFile = File_Load(data_ov002_022cbe40, 4, 0);
    }
    func_0208e2f4((volatile u16 *)0x04000050, 0x33, -16);
    func_0208e2f4((volatile u16 *)0x04001050, 0x33, -16);
    {
        u32 bits = (*(volatile u32 *)0x04000000 & 0x1f00) >> 8;
        *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | ((bits | 1) << 8);
    }
    func_0208ce70();
    func_0208ce5c();
    GX_SetBankForBG(0x60);
    GX_SetGraphicsMode(1, 5, 1);
    *(volatile u16 *)0x0400000c &= ~3;
    *(volatile u16 *)0x0400000c = (*(volatile u16 *)0x0400000c & 0x43) | 0x4700;
    MIi_CpuClearFast(0, G2_GetBG2ScrPtr(), 0x800);
    *(volatile u16 *)0x0400000e &= ~3;
    *(volatile u16 *)0x0400000e = (*(volatile u16 *)0x0400000e & 0x43) | 0x4f04;
    MIi_CpuClearFast(0, G2_GetBG3ScrPtr(), 0x800);
    GraphicsLoad_Init(&mainLoad);
    flags = mainLoad.flags;
    flags = (flags & ~0xf) | 2;
    mainLoad.task = firstFile;
    mainLoad.unk8 = 0;
    mainLoad.flags = flags;
    mainLoad.offset = 0;
    mainLoad.paletteOffset = 0;
    GraphicsLoad_Run(&mainLoad);
    GraphicsLoad_Init(&mainLoad);
    mainLoad.task = secondFile;
    mainLoad.flags = (mainLoad.flags & ~0xf) | 3;
    mainLoad.unk8 = 0;
    mainLoad.offset = 0;
    mainLoad.paletteOffset = -1;
    GraphicsLoad_Run(&mainLoad);
    GXS_SetGraphicsMode(5);
    *(volatile u16 *)0x0400100c &= ~3;
    *(volatile u16 *)0x0400100c = (*(volatile u16 *)0x0400100c & 0x43) | 0x5e10;
    MIi_CpuClearFast(0, G2S_GetBG2ScrPtr(), 0x800);
    *(volatile u16 *)0x0400100e &= ~3;
    *(volatile u16 *)0x0400100e = (*(volatile u16 *)0x0400100e & 0x43) | 0x5f18;
    MIi_CpuClearFast(0, G2S_GetBG3ScrPtr(), 0x800);
    GraphicsLoad_Init(&subLoad);
    flags = subLoad.flags;
    subLoad.unk8 = 0;
    subLoad.offset = 0;
    subLoad.flags = (flags & ~0xf) | 7;
    flags = subLoad.flags;
    bank = subLoad.bankFlags;
    subLoad.paletteOffset = 0x200;
    subLoad.flags = flags | 0x10;
    subLoad.bankFlags = (bank & ~0x1c000) | 0x1c000;
    subLoad.task = firstFile;
    GraphicsLoad_Run(&subLoad);
    GraphicsLoad_Init(&subLoad);
    subLoad.flags = (subLoad.flags & ~0xf) | 8;
    subLoad.task = secondFile;
    subLoad.unk8 = 0;
    subLoad.offset = 0;
    subLoad.flags |= 0x10;
    subLoad.bankFlags = (subLoad.bankFlags & ~0x1c000) | 0x1c000;
    subLoad.paletteOffset = 0x200;
    GraphicsLoad_Run(&subLoad);
    Task_Invoke(firstFile);
    Task_Invoke(secondFile);
    Ov002_StartDuelEffect(data_ov002_022d1a9c, DUEL_EFFECT_START_DELAY, 0);
}
