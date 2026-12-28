#include "game/ov002_banner.h"
#include "game/ov002_screen.h"
#include <nitro/g2.h>
#include <nitro/gx.h>
#include <nitro/mi.h>

typedef unsigned int u32;
typedef unsigned short u16;
/* BackgroundLoad of game/scene2d.h with plain words for the bitfields, which the bytes need. */
typedef struct {
    void *file;
    char *spriteData;
    int map, tileOffset;
    short paletteOffset;
    u16 spriteCount;
    u16 flags;                      /* bits 0 to 3 layer, bit 4 extended palette */
    u16 unk16;
    u32 placement;                  /* bits 14 to 16: extended palette slot */
    u32 width : 8, height : 8;
    char pad[8];
} Request;
extern int Duel_IsShadowDuel(void);
extern void *File_Load(void *path, int alignment, int group);
extern int GraphicsLoad_Init(Request *load);
extern int GraphicsLoad_Run(Request *load);
extern void Task_Invoke(void *block);
extern int Vram_ResetBgBanks(void);
extern int Vram_ResetObjBanks(void);
extern void G2x_SetPlaneBrightness(u16 *, int, int);
extern int Ov002_StartDuelEffect(void *effects, int mode, int);
extern char gOv002_ShadowOpeningBg2Path[], gOv002_ShadowDuelOpeningBg3Path[];
extern char gOv002_DuelStartBannerPath1[], gOv002_OpeningBg3Path[];
extern char gOv002_DuelEffects[];

/* Sets up both screens with the two backgrounds of the duel's opening, then starts the start
 * effect. A shadow duel has its own pictures. */
void Ov002_StartOpeningBanner(void) {
    Request mainLoad, subLoad;

    void *firstFile, *secondFile;
    u32 flags, placement;
    if (Duel_IsShadowDuel()) {
        firstFile = File_Load(gOv002_ShadowOpeningBg2Path, 4, 0);
        secondFile = File_Load(gOv002_ShadowDuelOpeningBg3Path, 4, 0);
    } else {
        firstFile = File_Load(gOv002_DuelStartBannerPath1, 4, 0);
        secondFile = File_Load(gOv002_OpeningBg3Path, 4, 0);
    }
    G2x_SetPlaneBrightness((volatile u16 *)0x04000050, 0x33, -16);
    G2x_SetPlaneBrightness((volatile u16 *)0x04001050, 0x33, -16);
    {
        u32 bits = (*(volatile u32 *)0x04000000 & 0x1f00) >> 8;
        *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | ((bits | 1) << 8);
    }
    Vram_ResetBgBanks();
    Vram_ResetObjBanks();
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
    mainLoad.file = firstFile;
    mainLoad.map = 0;
    mainLoad.flags = flags;
    mainLoad.tileOffset = 0;
    mainLoad.paletteOffset = 0;
    GraphicsLoad_Run(&mainLoad);
    GraphicsLoad_Init(&mainLoad);
    mainLoad.file = secondFile;
    mainLoad.flags = (mainLoad.flags & ~0xf) | 3;
    mainLoad.map = 0;
    mainLoad.tileOffset = 0;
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
    subLoad.map = 0;
    subLoad.tileOffset = 0;
    subLoad.flags = (flags & ~0xf) | 7;
    flags = subLoad.flags;
    placement = subLoad.placement;
    subLoad.paletteOffset = 0x200;
    subLoad.flags = flags | 0x10;
    subLoad.placement = (placement & ~0x1c000) | 0x1c000;
    subLoad.file = firstFile;
    GraphicsLoad_Run(&subLoad);
    GraphicsLoad_Init(&subLoad);
    subLoad.flags = (subLoad.flags & ~0xf) | 8;
    subLoad.file = secondFile;
    subLoad.map = 0;
    subLoad.tileOffset = 0;
    subLoad.flags |= 0x10;
    subLoad.placement = (subLoad.placement & ~0x1c000) | 0x1c000;
    subLoad.paletteOffset = 0x200;
    GraphicsLoad_Run(&subLoad);
    Task_Invoke(firstFile);
    Task_Invoke(secondFile);
    Ov002_StartDuelEffect(gOv002_DuelEffects, DUEL_EFFECT_START_DELAY, 0);
}
