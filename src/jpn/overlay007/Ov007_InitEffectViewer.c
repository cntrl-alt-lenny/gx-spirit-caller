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
    int *first = &gManualSort;
    int *second = &gDepthBufferW;

    MIi_CpuClearFast(OAM_HIDDEN, MAIN_OAM, OAM_SIZE);
    MIi_CpuClearFast(OAM_HIDDEN, SUB_OAM, OAM_SIZE);
    MIi_CpuClearFast(0, BG_PALETTE(0), PALETTES_SIZE);
    MIi_CpuClearFast(0, DB_BG_PALETTE(0), PALETTES_SIZE);
    Screen_Reset();
    GX_SetBankForLCDC(VRAM_ALL_BANKS);
    MIi_CpuClearFast(0, ALL_VRAM, ALL_VRAM_SIZE);
    GX_DisableBankForLCDC();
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
    Text_LoadFontsTo(4, gOv007_FontBuffer, 0x80000);
    Text_SetLanguage(LANGUAGE_JAPANESE);
    CardData_SetWork(&gOv007_GameText);
    CardData_Load(LANGUAGE_JAPANESE);
    GameText_Load(LANGUAGE_JAPANESE);
    ScriptPlayer_Init();
    ScriptPlayer_SetOption(2, 1);
    ScriptPlayer_SetObjectLimit(OBJECT_3D, 8);
    Object3d_Init(8);
    TextureVram_Init(VRAM_A | VRAM_B, VRAM_E, 0x18000, 0, 0x3000);
    Keys_SetFastRepeat(20, 1);
    Ov007_InitMenu(&gOv007_Menu);
    Ov007_InitView(&gOv007_View);
    return 1;
}
