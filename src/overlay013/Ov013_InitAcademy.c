#include "game/ov013_core.h"

/* First step: clears the work, sets video memory and both engines up and loads the texts. */
int Ov013_InitAcademy(void) {
    AcademyWork *work = &gOv013_Work;

    Fill32(0, work, sizeof(AcademyWork));
    Screen_Reset();
    GX_SetBankForLCDC(VRAM_ALL_BANKS);
    MIi_CpuClearFast(0, ALL_VRAM, ALL_VRAM_SIZE);
    GX_DisableBankForLCDC();
    MIi_CpuClearFast(OAM_HIDDEN, MAIN_OAM, OAM_SIZE);
    MIi_CpuClearFast(0, BG_PALETTE(0), PALETTES_SIZE);
    Ov000_InitScreens();

    G3X_InitMtxStack();
    GX_SetBankForBG(VRAM_A);
    GX_SetBankForBGExtPltt(VRAM_G);
    GX_SetBankForOBJ(VRAM_B);
    GX_SetBankForOBJExtPltt(VRAM_F);
    GX_SetGraphicsMode(1, 0, 0);
    Ov000_ShowPlanes(SCREEN_MAIN, PLANE_BG1 | PLANE_OBJ);
    /* Toon shading (not highlight), antialiasing, no alpha test, alpha blending. */
    REG_DISP3DCNT &= 0xffffcffd;
    REG_DISP3DCNT = (REG_DISP3DCNT & ~0x3000) | 0x10;
    REG_DISP3DCNT &= 0xcffb;
    REG_DISP3DCNT = (REG_DISP3DCNT & ~0x3000) | 8;
    REG_SWAP_BUFFERS = 2;                       /* the depth buffer has W values */
    G3X_SetClearColor(0, 31, 0x7fff, 63, 0);
    REG_VIEWPORT = 0xbfff0000;                  /* 256 x 192 */
    NNS_FndInitAllocatorForExpHeap(&gOv013_Work.allocator, gMemoryState.heap, 4);
    NNS_GfdInitFrmTexVramManager(2, 1);
    NNS_GfdInitFrmPlttVramManager(0x10000, 1);

    GX_SetBankForSubBG(VRAM_C);
    GX_SetBankForSubOBJ(VRAM_D);
    GX_SetBankForSubBGExtPltt(VRAM_H);
    GX_SetBankForSubOBJExtPltt(VRAM_I);
    GXS_SetGraphicsMode(0);
    Ov000_ShowPlanes(SCREEN_SUB, PLANE_OBJ);
    REG_POWCNT1 &= ~LCD_SWAP;
    REG_DISPCNT = (REG_DISPCNT & ~SPRITE_MAPPING_MASK) | SPRITE_MAPPING_1D_128K;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~SPRITE_MAPPING_MASK) | SPRITE_MAPPING_1D_128K;
    Layer_SetSpriteMapping(LAYER_OBJ, 2);
    Layer_SetSpriteMapping(LAYER_DB_OBJ, 2);

    Ov000_ClearBackground();
    CardData_SetWork(&gOv013_Scene.gameText);
    GameText_Load(gSave.language);
    Ov000_ClearBlockList();
    SpriteList_Create(ENGINE_MAIN);
    SpriteList_Create(ENGINE_SUB);
    NNS_G3dGlbInit();
    if (GetSystemWork()->noFade == 0) {
        Ov000_FadeIn(0, 16);
    }
    work->unk160 = 255;
    work->scrollX = 0;
    work->scrollY = 0;
    return 1;
}
