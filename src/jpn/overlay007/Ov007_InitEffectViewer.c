#include "../game/ov007_core.h"

/* DISPCNT, with the bits this function sets; with masks, as elsewhere, the code does not match. */
typedef struct {
    unsigned : 8;
    unsigned planes : 5;
    unsigned : 3;
    unsigned isOn : 1;
    unsigned : 15;
} DisplayControl;

int Ov007_InitEffectViewer(void) {
    volatile DisplayControl *subDisplay = (volatile DisplayControl *)&REG_DB_DISPCNT;
    int *first = &data_02103cc0;
    int *second = &data_020c3d68;

    MIi_CpuClearFast(OAM_HIDDEN, MAIN_OAM, OAM_SIZE);
    MIi_CpuClearFast(OAM_HIDDEN, SUB_OAM, OAM_SIZE);
    MIi_CpuClearFast(0, BG_PALETTE(0), PALETTES_SIZE);
    MIi_CpuClearFast(0, DB_BG_PALETTE(0), PALETTES_SIZE);
    func_02005910();
    GX_SetBankForLCDC(VRAM_ALL_BANKS);
    MIi_CpuClearFast(0, ALL_VRAM, ALL_VRAM_SIZE);
    func_0208cba8();
    GX_SetBankForBG(VRAM_F | VRAM_G);
    GX_SetBankForTex(VRAM_A | VRAM_B);
    GX_SetBankForTexPltt(VRAM_E);
    GX_SetBankForSubBG(VRAM_C);
    GX_SetBankForSubOBJ(VRAM_D);
    GX_SetBankForSubBGExtPltt(VRAM_H);
    GX_SetBankForSubOBJExtPltt(VRAM_I);
    REG_POWCNT1 |= LCD_SWAP;
    GX_SetGraphicsMode(1, 0, 1);
    GXS_SetGraphicsMode(0);
    ((volatile DisplayControl *)&REG_DISPCNT)->planes = 0;
    GX_DispOn();
    subDisplay->planes = 0;
    subDisplay->isOn = 1;
    *first = 1;
    *second = 0;
    func_0200195c(4, gOv007_FontBuffer, 0x80000);
    func_02001d48(LANGUAGE_JAPANESE);
    func_0202ada4(gOv007_GameText);
    func_0202adc8(LANGUAGE_JAPANESE);
    func_0202c01c(LANGUAGE_JAPANESE);
    func_02021010();
    func_0202113c(2, 1);
    func_02021160(OBJECT_3D, 8);
    func_0200acf0(8);
    func_0200f838(VRAM_A | VRAM_B, VRAM_E, 0x18000, 0, 0x3000);
    func_020057ac(20, 1);
    Ov007_InitMenu(&gOv007_Menu);
    Ov007_InitView(&gOv007_View);
    return 1;
}
