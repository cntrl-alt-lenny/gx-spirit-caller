#include "game/ov002_banner.h"
#include <nitro/g2.h>
#include <nitro/gx.h>
#include <nitro/mi.h>
#include <nitro/os_format.h>

typedef unsigned int u32;
typedef unsigned short u16;
/* BackgroundLoad of game/scene2d.h with plain words for the bitfields, which the bytes need. */
typedef struct {
    void *file;
    char *spriteData;
    int map, tileOffset;
    short paletteOffset;
    u16 spriteCount;
    u16 flags, unk16;               /* flags bits 0 to 3: layer */
    u32 placement;
    u32 width:8, height:8;
    char pad[8];
} Request;
struct Mtx22 { int _[4]; };
extern int GraphicsLoad_Init(Request *load);
extern int GraphicsLoad_Run(Request *load);
extern void *File_Load(void *path, int alignment, int group);
extern void Task_Invoke(void *block);
extern void MTX_SetScale22_(int *matrix, int a, int b);
extern int Vram_ResetObjBanks(void);
extern int Vram_ResetBgBanks(void);
extern void G2x_SetBGyAffine_(u32, const struct Mtx22 *, int, int, int, int);
extern void Ov002_StartDuelBannerMode(int *banner, unsigned int mode, int index);
extern signed char gOv002_RoundBannerMode2Bg2Path[], gOv002_RoundBannerMode2Bg3Path[], gOv002_MatchRoundBannerPath[],
        gOv002_RoundNumberBannerFormat[];
extern char gOv002_MainBg2Transform[], gOv002_MainBg3Transform[];
/* The members of gSharedState that are read here. */
extern struct { char pad[0xb88]; int duelType; int puzzle; u32 gameNumber; } gSharedState;
typedef enum { MODE_FALSE, MODE_TRUE } ModeBool;

static inline int IsMatchDuel(int duelType) {
    return duelType == 1 || duelType == 2;
}

/* Shows the banner before a duel of a match, with its number unless duelType is 2. Other duels
 * start the opening banner instead. */
void Ov002_StartRoundBanner(Ov002Banner *banner) {
    signed char path[32];
    Request load;

    struct Mtx22 matrix;
    void *bg2File, *bg3File;
    if (gSharedState.duelType == 2) {
        bg2File = File_Load(gOv002_RoundBannerMode2Bg2Path, 4, 0);
        bg3File = File_Load(gOv002_RoundBannerMode2Bg3Path, 4, 0);
    } else if ((ModeBool)IsMatchDuel(gSharedState.duelType)) {
        bg2File = File_Load(gOv002_MatchRoundBannerPath, 4, 0);
        OS_SPrintf(path, gOv002_RoundNumberBannerFormat, gSharedState.gameNumber + 1);
        bg3File = File_Load(path, 4, 0);
    } else {
        Ov002_StartDuelBannerMode(&banner->mode, BANNER_OPENING, 0);
        return;
    }
    Vram_ResetBgBanks();
    Vram_ResetObjBanks();
    GX_SetBankForBG(0x60);
    GX_SetGraphicsMode(1, 5, 1);
    *(volatile u16 *)0x0400000c = (*(volatile u16 *)0x0400000c & ~3) | 1;
    *(volatile u16 *)0x0400000c = (*(volatile u16 *)0x0400000c & 0x43) | 0x4700;
    MIi_CpuClearFast(0, G2_GetBG2ScrPtr(), 0x800);
    *(volatile u16 *)0x0400000e &= ~3;
    *(volatile u16 *)0x0400000e = (*(volatile u16 *)0x0400000e & 0x43) | 0x4f04;
    MIi_CpuClearFast(0, G2_GetBG3ScrPtr(), 0x800);
    GraphicsLoad_Init(&load);
    load.file = bg2File;
    load.flags = (load.flags & ~0xf) | 2;
    load.map = 0;
    load.tileOffset = 0;
    load.paletteOffset = 0;
    GraphicsLoad_Run(&load);
    GraphicsLoad_Init(&load);
    load.file = bg3File;
    load.flags = (load.flags & ~0xf) | 3;
    load.map = 0;
    load.tileOffset = 0;
    load.paletteOffset = -1;
    GraphicsLoad_Run(&load);
    Task_Invoke(bg2File);
    Task_Invoke(bg3File);
    *(u16 *)0x05000000 = 0;
    {
        u32 display = *(volatile u32 *)0x04000000 & ~0x1f00;
        *(volatile u32 *)0x04000000 = display;
    }
    MTX_SetScale22_((int *)&matrix, 0x800, 0x800);
    G2x_SetBGyAffine_((u32)gOv002_MainBg2Transform, &matrix, 128, 20, 0, -56);
    G2x_SetBGyAffine_((u32)gOv002_MainBg3Transform, &matrix, 128, 20, 0, -96);
}
