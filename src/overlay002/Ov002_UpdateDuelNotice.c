#include "game/scene2d.h"
#include "game/ov002_view.h"

struct Mtx22 { s32 m[4]; };                 /* <nitro/fx_mtx.h> has another u32 */

#define BG_AFFINE_256 0x4000                /* of BGCNT: 256 by 256 pixels for a turned layer */
#define PLANES_AND_BACKDROP 0x3f

extern int Vram_ResetBgBanks(void);
extern int Vram_ResetObjBanks(void);
extern void MTX_SetScale22_(int *matrix, int a, int b);
/* long, as s32 is in <nitro/types.h>: int gives other registers here. */
extern void G2x_SetBGyAffine_(unsigned long regAddress, const struct Mtx22 *mtx, long centerX,
        long centerY, long x, long y);
extern void Ov002_SetDuelStatusVisible(Ov002DuelStatus *status, int visible);
extern char gOv002_SurrenderNoticePath[];
extern char gOv002_TimeNotice0Path[];
extern char gOv002_ExtraNoticePath[];
extern char gOv002_SuddenNoticePath[];
extern char gOv002_MainBg2Transform[], gOv002_SubBg2Transform[];

/* One frame of a notice about giving up or about the time: it shrinks to its normal size while it
 * fades in, stays for 100 frames and fades out. Two of the notices are on both screens. */
void Ov002_UpdateDuelNotice(Ov002Banner *banner) {
    void *path;
    int height = 0;
    int bothScreens = 0;

    struct Mtx22 matrix;
    BackgroundLoad load;
    int alpha, remaining, half, y, scale;
    unsigned int planes;

    path = 0;
    switch (banner->mode) {
    case BANNER_SURRENDER:
        path = gOv002_SurrenderNoticePath;
        height = 48;
        break;
    case BANNER_TIME_0:
        path = gOv002_TimeNotice0Path;
        height = 40;
        break;
    case BANNER_TIME_1:
        path = gOv002_ExtraNoticePath;
        bothScreens = 1;
        height = 40;
        break;
    case BANNER_TIME_2:
        path = gOv002_SuddenNoticePath;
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
        Vram_ResetBgBanks();
        Vram_ResetObjBanks();
        GX_SetBankForBG(VRAM_F | VRAM_G);
        GX_SetGraphicsMode(1, 5, 1);
        REG_BG2CNT &= ~BGCNT_PRIORITY;
        REG_BG2CNT = (REG_BG2CNT & BGCNT_KEEP) | (BG_AFFINE_256 | BG_MAP(7) | BG_TILES(0));
        MIi_CpuClearFast(0, G2_GetBG2ScrPtr(), MAP_SIZE);
        MIi_CpuClearFast(0, G2_GetBG2CharPtr(), 2 * TILE_SIZE);
        if (bothScreens) {
            GXS_SetGraphicsMode(5);
            REG_DB_BG2CNT &= ~BGCNT_PRIORITY;
            REG_DB_BG2CNT = (REG_DB_BG2CNT & BGCNT_KEEP) |
                    (BG_AFFINE_256 | BG_MAP(30) | BG_TILES(4));
            MIi_CpuClearFast(0, G2S_GetBG2ScrPtr(), MAP_SIZE);
            MIi_CpuClearFast(0, G2S_GetBG2CharPtr(), 2 * TILE_SIZE);
        }
        GraphicsLoad_Init(&load);
        load.file = File_Load(path, 4, 0);
        load.layer = LAYER_BG2;
        load.map = 0;
        load.tileOffset = 2 * TILE_SIZE;
        load.useExtendedPalette = 0;
        load.paletteOffset = 0;
        GraphicsLoad_Run(&load);
        if (bothScreens) {
            load.layer = LAYER_DB_BG2;
            load.useExtendedPalette = 1;
            load.extendedSlot = 7;
            load.paletteOffset = EXTENDED_PALETTE_SIZE;
            GraphicsLoad_Run(&load);
        }
        Task_Invoke(load.file);
        MTX_SetScale22_((int *)&matrix, 0xc00, 0xc00);
        half = height / 2;
        y = -(96 - half);
        G2x_SetBGyAffine_((u32)gOv002_MainBg2Transform, &matrix, 128, half, 0, y);
        REG_BLDCNT = 0;
        if (bothScreens) {
            G2x_SetBGyAffine_((u32)gOv002_SubBg2Transform, &matrix, 128, half, 0, y);
            REG_DB_BLDCNT = 0;
        }
        banner->step++;
        banner->timer = 0;
        switch (banner->mode) {
        case BANNER_TIME_0:
            PLAY_SOUND(0x8b);
            break;
        case BANNER_SURRENDER:
            PLAY_SOUND(0x8d);
            break;
        case BANNER_TIME_1:
        case BANNER_TIME_2:
            PLAY_SOUND(0x8c);
            break;
        }
        break;
    case 2:
        alpha = banner->timer + 1;
        remaining = 16 - alpha;
        scale = FX(1) - (remaining << 11) / 16;
        banner->timer = alpha;
        MTX_SetScale22_((int *)&matrix, scale, scale);
        half = height / 2;
        y = -(96 - half);
        G2x_SetBGyAffine_((u32)gOv002_MainBg2Transform, &matrix, 128, half, 0, y);
        G2x_SetBlendAlpha_((void *)&REG_BLDCNT, PLANE_BG2, PLANES_AND_BACKDROP, alpha, remaining);
        planes = (REG_DISPCNT & PLANES_MASK) >> 8;
        REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK) | PLANES(planes | PLANE_BG2);
        if (bothScreens) {
            G2x_SetBGyAffine_((u32)gOv002_SubBg2Transform, &matrix, 128, half, 0, y);
            G2x_SetBlendAlpha_((void *)&REG_DB_BLDCNT, PLANE_BG2, PLANES_AND_BACKDROP, alpha,
                    remaining);
            planes = (REG_DB_DISPCNT & PLANES_MASK) >> 8;
            REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(planes | PLANE_BG2);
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
        G2x_SetBlendAlpha_((void *)&REG_BLDCNT, PLANE_BG2, PLANES_AND_BACKDROP, alpha, remaining);
        if (bothScreens) {
            G2x_SetBlendAlpha_((void *)&REG_DB_BLDCNT, PLANE_BG2, PLANES_AND_BACKDROP, alpha,
                    remaining);
        }
        if (banner->timer < 16) {
            return;
        }
        banner->step++;
        banner->timer = 0;
        break;
    case 5:
        planes = (REG_DISPCNT & PLANES_MASK) >> 8;
        REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK) | PLANES(planes & ~PLANE_BG2);
        REG_BLDCNT = 0;
        if (bothScreens) {
            planes = (REG_DB_DISPCNT & PLANES_MASK) >> 8;
            REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(planes & ~PLANE_BG2);
            REG_DB_BLDCNT = 0;
        }
        Ov002_SetDuelStatusVisible(&gOv002_DuelStatus, 1);
        banner->mode = BANNER_NONE;
        break;
    }
}
