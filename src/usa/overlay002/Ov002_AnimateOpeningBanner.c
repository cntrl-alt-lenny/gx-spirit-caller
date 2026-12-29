#include "../game/angle_tables.h"

#include "../game/ov002_view.h"
#include "../game/scene2d.h"

#define SOUND_OPENING 136
/* The plane bits of the blend registers and of the visible planes in DISPCNT. */
#define PLANE_BG2 4
#define PLANE_BG3 8
#define PICTURE_PLANES (PLANE_BG2 | PLANE_BG3)
#define OTHER_PLANES 51                 /* BG0, BG1, objects and backdrop */
#define ALL_PLANES 63

struct Mtx22; /* <nitro/fx_mtx.h>: the four elements of `matrix` */

extern void MTX_SetScale22_(int *matrix, int x, int y);
extern void MTX_Rot22_(int *matrix, int sine, int cosine);
extern void MTX_ScaleApply22(int *in, int *out, int x, int y);
extern void G2x_SetBGyAffine_(u32 reg, const struct Mtx22 *matrix, int centreX, int centreY, int x,
        int y);
extern void Ov002_EnableDuelStatus(Ov002DuelStatus *status, int enabled);
extern char gOv002_MainBg2Transform[], gOv002_MainBg3Transform[], gOv002_SubBg2Transform[],
        gOv002_SubBg3Transform[];          /* the last one is the sub screen's BG3 */

#define SET_LAYER(reg, y) \
    G2x_SetBGyAffine_((u32)(reg), (const struct Mtx22 *)matrix, 128, 28, 0, (y))
#define SHOW_PLANES(reg, planes) { \
    u32 visible = ((reg) & 0x1f00) >> 8; \
    (reg) = ((reg) & ~0x1f00) | ((visible | (planes)) << 8); \
}
#define HIDE_PLANES(reg, planes) { \
    u32 visible = ((reg) & 0x1f00) >> 8; \
    (reg) = ((reg) & ~0x1f00) | ((visible & ~(planes)) << 8); \
}

/* One frame of the duel's opening banner: the picture turns and scales into place, the rest of the
 * screen comes up from black, the layers slide, a white flash fades and the banner blends away. */
void Ov002_AnimateOpeningBanner(Ov002Banner *banner) {
    int matrix[4];
    int frame;

    ++banner->step;
    MTX_SetScale22_(matrix, 4096, 4096);
    if (banner->step == 13) {
        PLAY_SOUND(SOUND_OPENING);
    }
    frame = banner->step;
    if (frame <= 1) {
        SET_LAYER(gOv002_SubBg3Transform, 192);
    } else if (frame < 16) {
        int angle = (unsigned short)((frame << 16) / 16) >> 4;
        int scale;

        MTX_Rot22_(matrix, gSinCosTable[angle * 2], gSinCosTable[angle * 2 + 1]);
        scale = 65536 / (32 - frame);
        MTX_ScaleApply22(matrix, matrix, scale, scale);
        SET_LAYER(gOv002_MainBg2Transform, -68);
        SET_LAYER(gOv002_SubBg3Transform, -68);
        SHOW_PLANES(REG_DISPCNT, PLANE_BG2);
        SHOW_PLANES(REG_DB_DISPCNT, PLANE_BG3);
    } else if (frame < 40) {
        int brightness;

        SET_LAYER(gOv002_MainBg2Transform, -68);
        SET_LAYER(gOv002_MainBg3Transform, -192);
        SHOW_PLANES(REG_DISPCNT, PLANE_BG2);
        SET_LAYER(gOv002_SubBg2Transform, -192);
        SET_LAYER(gOv002_SubBg3Transform, -68);
        SHOW_PLANES(REG_DB_DISPCNT, PLANE_BG3);
        brightness = (frame - 16) / 2 - 16;
        G2x_SetPlaneBrightness(&REG_BLDCNT, OTHER_PLANES, brightness);
        G2x_SetPlaneBrightness(&REG_DB_BLDCNT, OTHER_PLANES, brightness);
    } else if (frame <= 56) {
        int done = (frame - 40) * 2;            /* of 32 steps */
        int left = 32 - done;
        int lowerY = (done * 96 + left * 324) / 32;
        int upperY = (done * 40 + left * - 188) / 32;
        int mainY = (done * 40 + left * 68) / 32;
        int subY = (done * 96 + left * 68) / 32;

        SET_LAYER(gOv002_MainBg2Transform, -mainY);
        if (upperY + 256 < 192) {
            REG_BG3CNT = (REG_BG3CNT & 0x43) | 0x4700;
            SET_LAYER(gOv002_MainBg3Transform, -(upperY + 256));
        } else if (lowerY < 192) {
            REG_BG3CNT = (REG_BG3CNT & 0x43) | 0x4f04;
            SET_LAYER(gOv002_MainBg3Transform, -lowerY);
        } else {
            SET_LAYER(gOv002_MainBg3Transform, -192);
        }
        if (lowerY - 256 >= - 56) {
            REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x5f18;
            SET_LAYER(gOv002_SubBg2Transform, -(lowerY - 256));
        } else if (upperY >= - 56) {
            REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x5e10;
            SET_LAYER(gOv002_SubBg2Transform, -upperY);
        } else {
            SET_LAYER(gOv002_SubBg2Transform, -192);
        }
        SET_LAYER(gOv002_SubBg3Transform, -subY);
        SHOW_PLANES(REG_DISPCNT, PICTURE_PLANES);
        SHOW_PLANES(REG_DB_DISPCNT, PICTURE_PLANES);
        REG_BLDCNT = 0;
        REG_DB_BLDCNT = 0;
    } else if (frame < 88) {
        int brightness = 16 - (frame - 56);

        if (brightness < 0) {
            return;
        }
        G2x_SetPlaneBrightness(&REG_BLDCNT, PICTURE_PLANES, brightness);
        G2x_SetPlaneBrightness(&REG_DB_BLDCNT, PICTURE_PLANES, brightness);
    } else if (frame < 104) {
        int done = frame - 88;                  /* of 16 steps */
        int left = 16 - done;

        G2x_SetBlendAlpha_(&REG_BLDCNT, PICTURE_PLANES, ALL_PLANES, left, done);
        G2x_SetBlendAlpha_(&REG_DB_BLDCNT, PICTURE_PLANES, ALL_PLANES, left, done);
    } else {
        HIDE_PLANES(REG_DISPCNT, PICTURE_PLANES);
        HIDE_PLANES(REG_DB_DISPCNT, PICTURE_PLANES);
        REG_BLDCNT = 0;
        REG_DB_BLDCNT = 0;
        banner->mode = BANNER_NONE;
        Ov002_EnableDuelStatus(&gOv002_DuelStatus, 1);
    }
}
