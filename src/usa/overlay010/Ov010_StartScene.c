/* The scene around the tutorial and the duel puzzles: the steps of both, the upper screen, and the
 * fades from and to black. What only one of the two does, it does in the function that each step
 * calls for its mode.
 *
 * The upper screen has its background on BG3. When the tutorial shows a card, main's page with its
 * text takes BG1 and BG2, its picture the sprites, and BG0 comes with a bar (/DataRoom/detail_bar).
 *
 * The three variables belong to this file: the functions reach the later two by their distance from
 * the first, which mwccarm only does for variables that the file defines. */
#include "../game/ov010_core.h"

#define MAPPING_1D 0x10                     /* of DISPCNT, for sprites with tiles */
#define BITMAP_MAPPING_MASK 0x400060        /* 0: bitmap sprites lie in a picture 128 wide */
#define TILES_START_MASK 0x07000000         /* of all layers of the main engine */
#define MAPS_START_MASK 0x38000000

Allocator gOv010_Allocator = {0};
AnimationControl gOv010_AnimationControl = {0};         /* set up, but not used */
Scene gOv010_Scene = {0};

extern int Scene_ReturnToPrevious(void);             /* goes back to the scene before; 0: there is none */
extern void Scene_SetFunction(SceneStep scene); /* the scene to run from now on */

int Ov010_StartScene(int mode) {
    u32 value;
    volatile u16 *control;

    REG_DISPCNT &= ~PLANES_MASK;
    REG_BLDCNT = 0;
    Fill32(0, &gOv010_Scene, sizeof(Scene));
    NNS_FndInitAllocatorForExpHeap(&gOv010_Allocator, gMemoryState.heap, 4);
    Screen_Reset();
    GX_SetBankForLCDC(VRAM_ALL_BANKS);
    MIi_CpuClearFast(0, ALL_VRAM, ALL_VRAM_SIZE);
    GX_DisableBankForLCDC();
    REG_POWCNT1 |= LCD_SWAP;
    MIi_CpuClearFast(ATTR0_HIDDEN, MAIN_OAM, OAM_SIZE);
    MIi_CpuClearFast(0, BG_PALETTE(0), PALETTES_SIZE);
    GX_SetBankForBG(VRAM_A);
    REG_DISPCNT &= ~TILES_START_MASK;
    REG_DISPCNT &= ~MAPS_START_MASK;
    GX_SetBankForLCDC(VRAM_B);
    GX_SetBankForOBJ(VRAM_E | VRAM_F);
    GX_SetBankForBGExtPltt(VRAM_G);
    GX_SetGraphicsMode(1, 0, 0);
    control = &REG_BG0CNT;
    value = control[0];
    value &= BGCNT_KEEP;
    value |= BG_MAP(3) | BG_SLOT_PLUS_2 | BG_256_COLOURS | BG_TILES(3);
    control[0] = value;
    value = control[1];
    value &= BGCNT_KEEP;
    value |= BG_MAP(2) | BG_SLOT_PLUS_2 | BG_TILES(4);
    control[1] = value;
    value = control[2];
    value &= BGCNT_KEEP;
    value |= BG_MAP(1) | BG_TILES(6);
    control[2] = value;
    value = control[3];
    value &= BGCNT_KEEP;
    value |= BG_MAP(0) | BG_256_COLOURS | BG_TILES(1);
    control[3] = value;
    REG_DISPCNT = (REG_DISPCNT & ~SPRITE_MAPPING_MASK) | MAPPING_1D;
    REG_DISPCNT &= ~BITMAP_MAPPING_MASK;
    SpriteList_Create(ENGINE_MAIN);
    NNS_G2dInitOamManagerModule();
    G2d_ReserveSpriteSlots(&gOv010_Scene.sprites, 0, 128, 0);
    NNS_G2dInitAnimCtrl(&gOv010_AnimationControl);
    Text_LoadHalfWidthFonts(15);
    CardData_SetWork(&gOv010_Scene.gameText);
    gOv010_Scene.gameText.language = gSave.language;
    CardData_Load(gOv010_Scene.gameText.language);
    gOv010_Scene.cardPage = CardText_GetState();
    gOv010_Scene.mode = mode;
    switch (mode) {
    case MODE_TUTORIAL:
        Ov010_InitTutorial();
        break;
    case MODE_PUZZLES:
        Ov010_InitPuzzles();
        break;
    }
    Ov010_InitSpriteProxies();
    return 1;
}

int Ov010_StartTutorial(void) {
    return Ov010_StartScene(MODE_TUTORIAL);
}

int Ov010_StartPuzzles(void) {
    return Ov010_StartScene(MODE_PUZZLES);
}

int Ov010_LoadGraphics(void) {
    Ov010_LoadBackground(MAIN_BG3, 1, BG_FILE_ACADEMY);
    Ov010_LoadBackground(MAIN_BG0, 1, BG_FILE_DETAIL_BAR);
    switch (gOv010_Scene.mode) {
    case MODE_TUTORIAL:
        Ov010_LoadTutorialGraphics();
        break;
    case MODE_PUZZLES:
        Ov010_LoadPuzzleGraphics();
        break;
    case MODE_3:
        break;
    }
    gOv010_Scene.fadeLength = SCREEN_FADE;
    gOv010_Scene.fade = SCREEN_FADE;
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, -16);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, -16);
    return 1;
}

/* Brings the upper screen out of black; the lower one follows it. */
int Ov010_FadeIn(void) {
    Scene *scene = &gOv010_Scene;
    int done = 0;
    int fade;

    REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK) | PLANES(PLANE_BG3 | PLANE_OBJ);
    REG_BG0CNT = (REG_BG0CNT & ~BGCNT_PRIORITY) | 3;
    REG_BG1CNT = (REG_BG1CNT & ~BGCNT_PRIORITY) | 1;
    REG_BG2CNT = (REG_BG2CNT & ~BGCNT_PRIORITY) | 2;
    REG_BG3CNT = (REG_BG3CNT & ~BGCNT_PRIORITY) | 3;
    GX_DispOn();
    fade = gOv010_Scene.fade - ONE_FRAME;
    gOv010_Scene.fade = fade;
    if (fade < 0) {
        scene->fade = 0;
    }
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, -(scene->fade * 16) / scene->fadeLength);
    if (scene->fade == 0) {
        GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, 0);
        done = 1;
    }
    switch (scene->mode) {
    case MODE_TUTORIAL:
        Ov010_FadeTutorialIn();
        break;
    case MODE_PUZZLES:
        Ov010_FadePuzzlesIn();
        break;
    case MODE_3:
        break;
    }
    return done;
}

int Ov010_UpdateScene(void) {
    Sprite *out = gOv010_CardSprites;
    int done = 0;
    Scene *scene = &gOv010_Scene;
    int count = 0;

    NNS_G2dApplyOamManagerToHW(&gOv010_Scene.sprites);
    NNS_G2dResetOamManagerBuffer(&gOv010_Scene.sprites);
    count += Ov010_AddCardSprites(&out, 0, gOv010_Scene.cardWeight);
    switch (gOv010_Scene.mode) {
    case MODE_TUTORIAL:
        done = Ov010_UpdateTutorial();
        break;
    case MODE_PUZZLES:
        done = Ov010_UpdatePuzzles();
        break;
    case MODE_3:
        break;
    }
    if (count > 0) {
        NNS_G2dEntryOamManagerOam(&scene->sprites, gOv010_CardSprites, (u16)count);
    }
    if (done == 1) {
        gOv010_Scene.fadeLength = SCREEN_FADE;
        gOv010_Scene.fade = SCREEN_FADE;
    }
    return done;
}

int Ov010_FadeOut(void) {
    u32 registers = 0x04000000;     /* those of the main engine; the macros do not match here */
    Scene *scene = &gOv010_Scene;
    int done = 0;
    int value;

    value = gOv010_Scene.fade - ONE_FRAME;
    gOv010_Scene.fade = value;
    if (value < 0) {
        scene->fade = 0;
    }
    value = -(scene->fade * 16) / scene->fadeLength;
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, -16 - value);
    if (scene->fade == 0) {
        value = *(u32 *)registers;
        value &= ~PLANES_MASK;
        *(u32 *)registers = value;
        GXx_SetMasterBrightness_((u16 *)(registers + 0x6c), -16);
        done = 1;
    }
    switch (scene->mode) {
    case MODE_TUTORIAL:
        Ov010_FadeTutorialOut();
        break;
    case MODE_PUZZLES:
        Ov010_FadePuzzlesOut();
        break;
    case MODE_3:
        break;
    }
    return done;
}

int Ov010_FinishScene(void) {
    CardData_Free();
    switch (gOv010_Scene.mode) {
    case MODE_TUTORIAL:
        Ov010_FinishTutorial();
        break;
    case MODE_PUZZLES:
        Ov010_FinishPuzzles();
        break;
    case MODE_3:
        break;
    }
    Text_FreeFonts();
    Memory_FreeGroups();
    return 1;
}

/* Runs the step whose turn it is. After the last one it starts the scene that follows, or goes back
 * to the one before; returns 1 when there is none. */
int Ov010_RunSteps(SceneStep *steps) {
    SceneStep step = steps[gSharedState.step];

    if (step) {
        if (step()) {
            gSharedState.step++;
        }
        return 0;
    }
    if (gOv010_Scene.next) {
        gSharedState.duelStep = 0;
        Scene_SetFunction(gOv010_Scene.next);
        return 0;
    }
    return !Scene_ReturnToPrevious();
}
