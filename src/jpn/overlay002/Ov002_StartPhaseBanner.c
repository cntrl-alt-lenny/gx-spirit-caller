#include "../game/scene2d.h"
#include "game/ov002_banner.h"
#include "../game/ov002_field.h"

struct Mtx22 { s32 m[4]; };                 /* <nitro/fx_mtx.h> has another u32 */

#define BG_AFFINE_256 0x4000                /* of BGCNT: 256 by 256 pixels for a turned layer */
#define PLANES_AND_BACKDROP 0x3f
#define REG_DB_BG3AFFINE 0x04001030

extern void MTX_SetScale22_(int *matrix, int a, int b);
extern void G2x_SetBGyAffine_(u32 regAddress, const struct Mtx22 *mtx, s32 centerX, s32 centerY,
        s32 scrollX, s32 scrollY);
extern char *gOv002_PhaseBannerNames[];
extern char gOv002_PhaseBannerPathFormat[];

/* Loads the name of the phase in banner->index, still transparent. Its place follows the layout of
 * the screen that the player has chosen. */
void Ov002_StartPhaseBanner(Ov002Banner *banner) {
    char path[32];
    BackgroundLoad load;

    struct Mtx22 matrix;
    int layout, x, y;

    GXS_SetGraphicsMode(5);
    REG_DB_BG3CNT &= ~BGCNT_PRIORITY;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & BGCNT_KEEP) | (BG_AFFINE_256 | BG_MAP(31) | BG_TILES(6));
    MIi_CpuClearFast(0, G2S_GetBG3ScrPtr(), MAP_SIZE);
    OS_SPrintf(path, gOv002_PhaseBannerPathFormat, gOv002_PhaseBannerNames[banner->index]);
    GraphicsLoad_Init(&load);
    load.file = File_Load(path, 4, 0);
    load.layer = LAYER_DB_BG3;
    load.map = 0;
    load.tileOffset = 0;
    load.useExtendedPalette = 1;
    load.extendedSlot = 7;
    load.paletteOffset = EXTENDED_PALETTE_SIZE;
    GraphicsLoad_Run(&load);
    Task_Invoke(load.file);
    if (banner->index == BATTLE_PHASE) {
        PLAY_SOUND(0x87);
    }
    layout = (int)gSave.duelLayout;
    x = layout % 2 ? -12 : 12;
    y = layout / 2 ? 72 : 88;
    MTX_SetScale22_(matrix.m, 0xc00, 0xc00);
    G2x_SetBGyAffine_(REG_DB_BG3AFFINE, &matrix, 128, 16, -x, -y);
    G2x_SetBlendAlpha_((void *)&REG_DB_BLDCNT, PLANE_BG3, PLANES_AND_BACKDROP, 0, 16);
    {
        u32 planes = (REG_DB_DISPCNT & PLANES_MASK) >> 8;

        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(planes | PLANE_BG3);
    }
}
