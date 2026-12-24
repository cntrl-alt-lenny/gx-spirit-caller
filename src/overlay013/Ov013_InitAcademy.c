#include "game/ov013_core.h"

/* First step: clears the work, sets video memory and both engines up and loads the texts. */
int Ov013_InitAcademy(void) {
    AcademyWork *work = &gOv013_Work;

    Fill32(0, work, sizeof(AcademyWork));
    func_0200592c();
    GX_SetBankForLCDC(VRAM_ALL_BANKS);
    MIi_CpuClearFast(0, ALL_VRAM, ALL_VRAM_SIZE);
    func_0208cc90();
    MIi_CpuClearFast(OAM_HIDDEN, MAIN_OAM, OAM_SIZE);
    MIi_CpuClearFast(0, BG_PALETTE(0), PALETTES_SIZE);
    func_ov000_021ab21c();

    G3X_InitMtxStack();
    GX_SetBankForBG(VRAM_A);
    GX_SetBankForBGExtPltt(VRAM_G);
    GX_SetBankForOBJ(VRAM_B);
    GX_SetBankForOBJExtPltt(VRAM_F);
    GX_SetGraphicsMode(1, 0, 0);
    func_ov000_021ab4bc(0, PLANE_BG1 | PLANE_OBJ);
    /* Toon shading (not highlight), antialiasing, no alpha test, alpha blending. */
    REG_DISP3DCNT &= 0xffffcffd;
    REG_DISP3DCNT = (REG_DISP3DCNT & ~0x3000) | 0x10;
    REG_DISP3DCNT &= 0xcffb;
    REG_DISP3DCNT = (REG_DISP3DCNT & ~0x3000) | 8;
    REG_SWAP_BUFFERS = 2;
    G3X_SetClearColor(0, 31, 0x7fff, 63, 0);
    REG_VIEWPORT = 0xbfff0000;                  /* 256 x 192 */
    NNS_FndInitAllocatorForExpHeap(&gOv013_Allocator, data_02104f1c.heap, 4);
    NNS_GfdInitFrmTexVramManager(2, 1);
    NNS_GfdInitFrmPlttVramManager(0x10000, 1);

    GX_SetBankForSubBG(VRAM_C);
    GX_SetBankForSubOBJ(VRAM_D);
    GX_SetBankForSubBGExtPltt(VRAM_H);
    GX_SetBankForSubOBJExtPltt(VRAM_I);
    GXS_SetGraphicsMode(0);
    func_ov000_021ab4bc(1, PLANE_OBJ);
    REG_POWCNT1 &= ~LCD_SWAP;
    REG_DISPCNT = (REG_DISPCNT & ~SPRITE_MAPPING_MASK) | SPRITE_MAPPING_1D_128K;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~SPRITE_MAPPING_MASK) | SPRITE_MAPPING_1D_128K;
    func_0201d5c0(LAYER_OBJ, 2);
    func_0201d5c0(LAYER_DB_OBJ, 2);

    func_ov000_021af4bc();
    func_0202adf8(gOv013_Scene.gameText);
    func_0202c070(data_02104f4c.language);
    func_ov000_021aae54();
    func_02005bfc(ENGINE_MAIN);
    func_02005bfc(ENGINE_SUB);
    NNS_G3dGlbInit();
    if (SYSTEM_WORK()->noFade == 0) {
        func_ov000_021ab6ec(0, 16);
    }
    work->unk160 = 255;
    work->scrollX = 0;
    work->scrollY = 0;
    return 1;
}
