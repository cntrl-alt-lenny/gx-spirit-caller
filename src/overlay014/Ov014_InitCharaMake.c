#include "game/ov014_core.h"

/* First step, and again after the keyboard: video memory, layers, texts and fonts, then the
 * character and the menu. The first time the scene only goes on to the keyboard. */
int Ov014_InitCharaMake(void) {
    u16 palette[16];

    MIi_CpuClearFast(OAM_HIDDEN, MAIN_OAM, OAM_SIZE);
    MIi_CpuClearFast(OAM_HIDDEN, SUB_OAM, OAM_SIZE);
    MIi_CpuClearFast(0, BG_PALETTE(0), PALETTES_SIZE);
    MIi_CpuClearFast(0, DB_BG_PALETTE(0), PALETTES_SIZE);
    Screen_Reset();
    GX_SetBankForLCDC(VRAM_ALL_BANKS);
    MIi_CpuClearFast(0, ALL_VRAM, ALL_VRAM_SIZE);
    GX_DisableBankForLCDC();
    /* This variable is only there to match. */
    {
        u16 power = REG_POWCNT1;

        power |= LCD_SWAP;
        REG_POWCNT1 = power;
    }

    GX_SetGraphicsMode(1, 0, 0);
    GX_SetBankForBG(VRAM_B | VRAM_C);
    GX_SetBankForBGExtPltt(VRAM_E);
    GX_SetBankForOBJ(VRAM_A);
    GX_SetBankForOBJExtPltt(VRAM_F);
    REG_DISPCNT = (REG_DISPCNT & ~SPRITE_MAPPING_MASK) | SPRITE_MAPPING_1D_128K;
    Layer_SetSpriteMapping(LAYER_OBJ, 2);
    REG_BG3CNT = (REG_BG3CNT & BGCNT_KEEP) | BG_256_COLOURS | BG_MAP(15);
    REG_BG3CNT = (REG_BG3CNT & ~BGCNT_PRIORITY) | 3;

    GXS_SetGraphicsMode(0);
    GX_SetBankForSubBG(VRAM_H);
    GX_SetBankForSubOBJ(VRAM_D);
    GX_SetBankForSubOBJExtPltt(VRAM_I);
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~SPRITE_MAPPING_MASK) | SPRITE_MAPPING_1D_128K;
    Layer_SetSpriteMapping(LAYER_DB_OBJ, 2);
    REG_DB_BG3CNT = (REG_DB_BG3CNT & BGCNT_KEEP) | BG_MAP(15);
    REG_DB_BG3CNT = (REG_DB_BG3CNT & ~BGCNT_PRIORITY) | 3;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & BGCNT_KEEP) | BG_MAP(14);
    REG_DB_BG2CNT = (REG_DB_BG2CNT & ~BGCNT_PRIORITY) | 2;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & BGCNT_KEEP) | BG_HEIGHT_512 | BG_MAP(13);
    REG_DB_BG1CNT = (REG_DB_BG1CNT & ~BGCNT_PRIORITY) | 1;
    REG_DB_BG0CNT = (REG_DB_BG0CNT & BGCNT_KEEP) | BG_HEIGHT_512 | BG_MAP(11);
    REG_DB_BG0CNT = REG_DB_BG0CNT & ~BGCNT_PRIORITY;
    REG_DISPCNT &= ~PLANES_MASK;
    GX_DispOn();
    REG_DB_DISPCNT &= ~PLANES_MASK;
    REG_DB_DISPCNT |= DISPLAY_ON;

    SpriteList_Create(ENGINE_MAIN | ENGINE_SUB);
    Touch_Init();
    gOv014_Scene.nameFirst = 0;
    if (gOv014_Scene.step == STEP_INIT) {
        CardData_SetWork(&gOv014_Scene.gameText);
        CardData_Load(gSave.language);
        GameText_Load(gSave.language);
        gOv014_Scene.nameFirst = 1;
    }
    Text_LoadFontsTo(4, gOv014_FontMemory, FONT_MEMORY_SIZE);
    Text_SetWidthModeForLanguage(gSave.language);
    Palette_MakeGradient(palette, 0x7fff, 0x810);
    MIi_CpuCopyFast(palette, DB_BG_PALETTE(0), PALETTE_SIZE);
    GXx_SetMasterBrightness_((u16 *)&REG_MASTER_BRIGHT, -16);
    GXx_SetMasterBrightness_((u16 *)&REG_DB_MASTER_BRIGHT, -16);

    if (gOv014_Scene.nameFirst == 0) {
        Ov014_InitPlayer(&gOv014_Player);
    }
    Ov014_InitMenu(&gOv014_Menu);
    gOv014_Scene.step = STEP_UPDATE - 1;    /* Ov014_RunCharaMakeScene adds 1 */
    return 1;
}
