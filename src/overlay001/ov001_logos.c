/* Overlay 1: the logos when the game starts.
 *
 * Two pairs of pictures come one after the other, one picture for each screen. Each pair fades in
 * for a second, stays for two and fades out for one. No key ends it early. The Japanese version
 * shows the logo of Konami and then who the story is from: the author on the upper screen, the
 * manga and its magazine on the lower one. The others show "Licensed by Nintendo" and the logo of
 * Konami, both on the upper screen only.
 *
 * The files are in /logo. The table of scenes in main (gSceneTable) calls it "logo", in
 * Japanese. It runs on top of overlay 0, which has the functions for the brightness. */
#include "game/ov000_core.h"

extern int Ov001_InitLogos(void);
extern int Ov001_ShowFirstPictures(void);
extern int Ov001_UpdateLogos(void);
extern int Ov001_FinishLogos(void);

typedef struct {
    u32 state : 8;                  /* LOGOS_ */
    u32 timer : 8;                  /* frames since the pair of pictures began */
    u32 pair : 8, : 8;
} Logos;
enum { LOGOS_RUN, LOGOS_FADE = 10 };        /* nothing sets the second one */
/* The value is needed: without it Ov001_UpdateLogos loads the address only once. */
Logos gOv001_Logos = {0};

/* When a pair is as bright as its pictures, begins to go, and is gone, in frames */
#define FADE_IN_END 60
#define FADE_OUT_START 180
#define FADE_OUT_END 240
#define PAIRS 2

#pragma explicit_zero_data on       /* the original has it in .data, not in .bss */
char gOv001_NoPicture[] = "";
#pragma explicit_zero_data off
SceneStep gOv001_LogoSteps[] = {
    Ov001_InitLogos, Ov001_ShowFirstPictures, Ov001_UpdateLogos, Ov001_FinishLogos, 0
};
/* Every object starts at a multiple of 4. The last one has its full 28 bytes, so that the empty
 * string of Ov001_LoadPictures behind it does too. */
#define PATH __attribute__((aligned(4))) char
PATH gOv001_NintendoLogo[] = "/logo/nintendo.LZ5bg";
PATH gOv001_KonamiLogo[] = "/logo/konamilogo256.LZ5bg";
PATH gOv001_YuugiLogo1[] = "/logo/yuugilogo1_256.LZ5bg";
PATH gOv001_YuugiLogo2[28] = "/logo/yuugilogo2_256.LZ5bg";

typedef struct {
    const char *upper, *lower;
} PicturePair;
typedef struct {
    PicturePair pairs[2][PAIRS + 1];        /* the last one of each row is empty */
} PictureTable;
/* For the Japanese version, and for the others */
const PictureTable gOv001_Pictures = { {
    {
        { gOv001_KonamiLogo, gOv001_NoPicture },
        { gOv001_YuugiLogo1, gOv001_YuugiLogo2 },
        { 0, 0 }
    },
    {
        { gOv001_NintendoLogo, gOv001_NoPicture },
        { gOv001_KonamiLogo, gOv001_NoPicture },
        { 0, 0 }
    }
} };

/* First step: empties the video memory and sets both screens up, black, with the main engine on
 * the lower one. */
int Ov001_InitLogos(void) {
    Fill32(0, &gOv001_Logos, sizeof(gOv001_Logos));
    REG_POWCNT1 &= ~LCD_SWAP;
    Screen_Reset();
    GX_SetBankForLCDC(VRAM_ALL_BANKS);
    MIi_CpuClearFast(0, ALL_VRAM, ALL_VRAM_SIZE);
    GX_DisableBankForLCDC();
    MIi_CpuClearFast(OAM_HIDDEN, MAIN_OAM, OAM_SIZE);
    MIi_CpuClearFast(OAM_HIDDEN, SUB_OAM, OAM_SIZE);
    MIi_CpuClearFast(0, BG_PALETTE(0), PALETTES_SIZE);
    MIi_CpuClearFast(0, DB_BG_PALETTE(0), PALETTES_SIZE);
    Ov000_InitScreens();
    REG_DISPCNT &= ~PLANES_MASK;
    REG_DB_DISPCNT &= ~PLANES_MASK;
    Ov000_AddBrightPlanes(SCREEN_MAIN, PLANE_BG0);
    Ov000_AddBrightPlanes(SCREEN_SUB, PLANE_BG0);
    Ov000_SetBrightness(SCREEN_MAIN, -16);
    Ov000_SetBrightness(SCREEN_SUB, -16);
    Ov000_UpdateScreens();
    GXx_SetMasterBrightness_((u16 *)&REG_MASTER_BRIGHT, 0);
    GXx_SetMasterBrightness_((u16 *)&REG_DB_MASTER_BRIGHT, 0);
    GX_SetBankForBG(VRAM_A);
    GX_SetBankForOBJ(VRAM_B);
    GX_SetGraphicsMode(1, 0, 0);
    REG_DISPCNT &= ~0x07000000;             /* tiles and maps from the start of the memory */
    REG_DISPCNT &= ~0x38000000;
    /* The 3D engine, which nothing here uses: toon shading and not highlights, smooth edges on,
     * the alpha test off, blending on. */
    REG_DISP3DCNT &= ~0x3002;
    REG_DISP3DCNT = (REG_DISP3DCNT & ~0x3000) | 0x10;
    REG_DISP3DCNT &= (u16)~0x3004;          /* needs the cast; the line above must not have it */
    REG_DISP3DCNT = (REG_DISP3DCNT & ~0x3000) | 8;
    GX_SetBankForSubBG(VRAM_C);
    GX_SetBankForSubOBJ(VRAM_D);
    GXS_SetGraphicsMode(0);
    SpriteList_Create(ENGINE_MAIN);
    SpriteList_Create(ENGINE_SUB);
    return 1;
}

static inline void loadPicture(const char *path, int layer) {
    GraphicsLoadRequest load;

    GraphicsLoad_Init(&load);
    load.file = File_Load(path, 4, 0);
    load.layer = layer;
    load.x = 0;
    load.y = 0;
    load.map = 0;
    load.tileOffset = 0;
    load.useExtendedPalette = 0;
    load.paletteOffset = 0;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);
}

/* Loads a pair of pictures. The lower one can be missing; then the lower screen keeps its own. */
void Ov001_LoadPictures(int pair) {
    const PictureTable table = gOv001_Pictures;
    int row = gSharedState.version != 0;

    if (strcmp(table.pairs[row][pair].lower, "") != 0) {
        loadPicture(table.pairs[row][pair].lower, LAYER_BG0);
    }
    loadPicture(table.pairs[row][pair].upper, LAYER_DB_BG0);
}

/* Second step: loads the first pair and turns both screens on. */
int Ov001_ShowFirstPictures(void) {
    REG_BG0CNT = (REG_BG0CNT & BGCNT_KEEP) | BG_256_COLOURS | BG_TILES(1);
    REG_DB_BG0CNT = (REG_DB_BG0CNT & BGCNT_KEEP) | BG_256_COLOURS | BG_TILES(1);
    Ov001_LoadPictures(gOv001_Logos.pair);
    Ov000_ShowPlanes(SCREEN_MAIN, PLANE_BG0);
    Ov000_ShowPlanes(SCREEN_SUB, PLANE_BG0);
    REG_DISPCNT = (REG_DISPCNT & ~SPRITE_MAPPING_MASK) | SPRITE_MAPPING_1D_128K;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~SPRITE_MAPPING_MASK) | SPRITE_MAPPING_1D_128K;
    Layer_SetSpriteMapping(LAYER_OBJ, 2);
    Layer_SetSpriteMapping(LAYER_DB_OBJ, 2);
    GX_DispOn();
    REG_DB_DISPCNT |= DISPLAY_ON;
    return 1;
}

/* Third step: one frame of the logos. */
int Ov001_UpdateLogos(void) {
    Logos *logos = &gOv001_Logos;
    int done = 0;

    switch (gOv001_Logos.state) {
    case LOGOS_RUN: {
        int timer = logos->timer;

        if (timer <= FADE_IN_END) {
            int brightness;

            Ov000_AddBrightPlanes(SCREEN_MAIN, PLANE_BG0);
            Ov000_AddBrightPlanes(SCREEN_SUB, PLANE_BG0);
            brightness = timer * 16 / FADE_IN_END - 16;
            Ov000_SetBrightness(SCREEN_MAIN, brightness);
            Ov000_SetBrightness(SCREEN_SUB, brightness);
        } else if (timer < FADE_OUT_START) {
            /* The pictures stay. */
        } else if (timer <= FADE_OUT_END) {
            int brightness;

            Ov000_AddBrightPlanes(SCREEN_MAIN, PLANE_BG0);
            Ov000_AddBrightPlanes(SCREEN_SUB, PLANE_BG0);
            /* -64 to -80, of which Ov000_SetBrightness keeps six bits: 0 to -16. */
            brightness = -((timer + 60) * 16) / 60;
            Ov000_SetBrightness(SCREEN_MAIN, brightness);
            Ov000_SetBrightness(SCREEN_SUB, brightness);
        } else {
            int pair = logos->pair;

            if (pair + 1 >= PAIRS) {
                done = 1;
            } else {
                Ov001_LoadPictures(pair + 1);
                logos->pair = (u8)(pair + 1);
                timer = 0;
            }
        }
        logos->timer = (u8)(timer + 1);
        break;
    }
    case LOGOS_FADE:
        if (Ov000_IsFadeOver()) {
            done = 1;
        }
        break;
    }
    SpriteList_Send(ENGINE_MAIN);
    SpriteList_Send(ENGINE_SUB);
    SpriteList_Clear(ENGINE_MAIN);
    SpriteList_Clear(ENGINE_SUB);
    Ov000_UpdateScreens();
    return done;
}

/* Last step */
int Ov001_FinishLogos(void) {
    SpriteList_Free(ENGINE_MAIN);
    SpriteList_Free(ENGINE_SUB);
    Memory_FreeGroups();
    return 1;
}

/* The function of the scene: one step a frame; returns 1 after the last one. */
int Ov001_RunLogoScene(void) {
    SceneStep step = gOv001_LogoSteps[gSharedState.step];

    if (step != 0) {
        if (step()) {
            gSharedState.step++;
        }
        return 0;
    }
    return 1;
}
