#include "../game/background_load.h"
#include "game/ov002_banner.h"
#include <nitro/g2.h>
#include <nitro/gx.h>
#include <nitro/mi.h>
#include <nitro/os_format.h>

typedef unsigned int u32;
typedef unsigned short u16;

/* The sub engine's BG2 and BG3 control registers, as in scene2d.h. */
#define REG_DB_BG2CNT (*(volatile u16 *)0x0400100c)
#define REG_DB_BG3CNT (*(volatile u16 *)0x0400100e)

struct Mtx22 { int _[4]; };
extern void *File_Load(const char *path, int alignment, int group);
extern void Memory_Free(void *block);
struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern void MTX_SetScale22_(int *matrix, int a, int b);
extern void G2x_SetBGyAffine_(u32 regAddress, const struct Mtx22 *mtx, int centerX, int centerY,
        int scrollX, int scrollY);
extern char gOv002_TurnBannerPathFormat[];
extern char gOv002_SubBg2Transform[];
extern char gOv002_SubBg3Transform[];      /* the sub engine's BG3 transform */
extern struct { u32 playTime; u32 language:3; u32 duelLayout:2; u32 :27; } gSave;

/* Sets up the next turn banner on the sub screen: its own picture on BG2 and the other index's on
 * BG3, placed by the duel layout. */
void Ov002_StartNextTurnBanner(Ov002Banner *banner) {
    char path[32];
    GraphicsLoadRequest load;

    struct Mtx22 m;
    int layout, x, y;
    GXS_SetGraphicsMode(5);
    REG_DB_BG2CNT &= ~3;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x5e10;
    MIi_CpuClearFast(0, G2S_GetBG2ScrPtr(), 0x800);
    REG_DB_BG3CNT &= ~3;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 0x5f18;
    MIi_CpuClearFast(0, G2S_GetBG3ScrPtr(), 0x800);
    OS_SPrintf(path, gOv002_TurnBannerPathFormat, banner->index);
    GraphicsLoad_Init(&load);
    load.file = File_Load(path, 4, 0);
    load.layer = 7;
    load.map = 0;
    load.tileOffset = 0;
    load.useExtendedPalette = 1;
    load.extendedSlot = 7;
    load.paletteOffset = 0x200;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);
    OS_SPrintf(path, gOv002_TurnBannerPathFormat, 1 - banner->index);
    GraphicsLoad_Init(&load);
    load.file = File_Load(path, 4, 0);
    load.layer = 8;
    load.map = 0;
    load.tileOffset = 0;
    load.useExtendedPalette = 1;
    load.extendedSlot = 7;
    load.paletteOffset = 0x200;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);
    layout = (int)gSave.duelLayout;
    x = layout % 2 ? -12 : 12;
    y = layout / 2 ? 72 : 88;
    MTX_SetScale22_((int *)&m, 0x1000, 0x1000);
    G2x_SetBGyAffine_((u32)gOv002_SubBg2Transform, &m, 128, 16, -x, -y);
    {
        MTX_SetScale22_((int *)&m, 0x2000, 0x2000);
        G2x_SetBGyAffine_((u32)gOv002_SubBg3Transform, &m, 128, 16, -x, -y);
    }
    Sound_PlayEffect(0x89, -1, 0, 1);
}
