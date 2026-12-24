#include "../game/ov003_core.h"

int Ov003_InitJanken(void) {
    REG_DISPCNT = REG_DISPCNT & ~PLANES_MASK;
    REG_DB_DISPCNT = REG_DB_DISPCNT & ~PLANES_MASK;
    MIi_CpuClearFast(OAM_HIDDEN, MAIN_OAM, OAM_SIZE);
    MIi_CpuClearFast(OAM_HIDDEN, SUB_OAM, OAM_SIZE);
    MIi_CpuClearFast(0, BG_PALETTE(0), PALETTES_SIZE);
    MIi_CpuClearFast(0, DB_BG_PALETTE(0), PALETTES_SIZE);
    func_02005910();
    GX_SetBankForLCDC(VRAM_ALL_BANKS);
    MIi_CpuClearFast(0, ALL_VRAM, ALL_VRAM_SIZE);
    func_0208cba8();
    {
        u16 power = REG_POWCNT1;

        power |= LCD_SWAP;
        REG_POWCNT1 = power;
    }

    GX_SetGraphicsMode(1, 0, 0);
    GX_SetBankForBG(VRAM_A);
    GX_SetBankForBGExtPltt(VRAM_E);
    GX_SetBankForOBJ(VRAM_B);
    GX_SetBankForOBJExtPltt(VRAM_F);
    REG_DISPCNT = (REG_DISPCNT & ~SPRITE_MAPPING_MASK) | SPRITE_MAPPING_1D_128K;
    func_0201d56c(LAYER_OBJ, 2);
    REG_BG3CNT = (REG_BG3CNT & BGCNT_KEEP) | BG_MAP(31);
    REG_BG2CNT = (REG_BG2CNT & BGCNT_KEEP) | BG_WIDTH_512 | BG_MAP(29) | BG_256_COLOURS;
    REG_BG1CNT = (REG_BG1CNT & BGCNT_KEEP) | BG_WIDTH_512 | BG_MAP(27);
    REG_BG0CNT = (REG_BG0CNT & BGCNT_KEEP) | BG_MAP(26);

    GXS_SetGraphicsMode(0);
    GX_SetBankForSubBG(VRAM_C);
    GX_SetBankForSubBGExtPltt(VRAM_H);
    GX_SetBankForSubOBJ(VRAM_D);
    GX_SetBankForSubOBJExtPltt(VRAM_I);
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~SPRITE_MAPPING_MASK) | SPRITE_MAPPING_1D_128K;
    func_0201d56c(LAYER_DB_OBJ, 2);
    REG_DB_BG3CNT = (REG_DB_BG3CNT & BGCNT_KEEP) | BG_MAP(31);
    REG_DB_BG2CNT = (REG_DB_BG2CNT & BGCNT_KEEP) | BG_WIDTH_512 | BG_MAP(29) | BG_256_COLOURS;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & BGCNT_KEEP) | BG_WIDTH_512 | BG_MAP(27);
    REG_DB_BG0CNT = (REG_DB_BG0CNT & BGCNT_KEEP) | BG_MAP(26);

    func_02005be0(ENGINE_MAIN | ENGINE_SUB);
    func_02005ec4();
    func_0202ada4(gOv003_GameText);
    func_0202adc8(data_02104e6c.language);
    func_0202c01c(data_02104e6c.language);
    func_02001a14(6);
    func_02001d48(data_02104e6c.language);
    OS_InitTick();
    Ov003_LoadGraphics(&gOv003_Janken);
    func_0208e2f4(&REG_BLDCNT, 0, 0);
    func_0208e2f4(&REG_DB_BLDCNT, 0, 0);
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, 0);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, 0);
    func_020a985c(data_02103fcc.frame);

    REG_BG3CNT = (REG_BG3CNT & ~BGCNT_PRIORITY) | 3;
    REG_BG2CNT = (REG_BG2CNT & ~BGCNT_PRIORITY) | 2;
    REG_BG1CNT = (REG_BG1CNT & ~BGCNT_PRIORITY) | 1;
    REG_BG0CNT = REG_BG0CNT & ~BGCNT_PRIORITY;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & ~BGCNT_PRIORITY) | 3;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & ~BGCNT_PRIORITY) | 2;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & ~BGCNT_PRIORITY) | 1;
    REG_DB_BG0CNT = REG_DB_BG0CNT & ~BGCNT_PRIORITY;
    return 1;
}
