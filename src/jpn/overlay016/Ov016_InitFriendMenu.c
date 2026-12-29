#include "../game/ov016_core.h"

/* First step: the friends, video memory, layers, texts and fonts, then the menu. */
int Ov016_InitFriendMenu(void) {
    Save_ReadFriends(gOv016_Friends);
    Ov016_SortRoster();

    MIi_CpuClearFast(OAM_HIDDEN, MAIN_OAM, OAM_SIZE);
    MIi_CpuClearFast(OAM_HIDDEN, SUB_OAM, OAM_SIZE);
    MIi_CpuClearFast(0, BG_PALETTE(0), PALETTES_SIZE);
    MIi_CpuClearFast(0, DB_BG_PALETTE(0), PALETTES_SIZE);
    Screen_Reset();
    GX_SetBankForLCDC(VRAM_ALL_BANKS);
    MIi_CpuClearFast(0, ALL_VRAM, ALL_VRAM_SIZE);
    GX_DisableBankForLCDC();

    REG_BLDCNT = 0;
    REG_DB_BLDCNT = 0;
    G2x_SetBlendAlpha_(&REG_BLDCNT, 0, 0, 0, 0);
    G2x_SetBlendAlpha_(&REG_DB_BLDCNT, 0, 0, 0, 0);
    G2x_SetPlaneBrightness(&REG_BLDCNT, 0, 0);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0, 0);
    REG_POWCNT1 |= LCD_SWAP;

    GX_SetGraphicsMode(1, 0, 0);
    GX_SetBankForBG(VRAM_A);
    GX_SetBankForBGExtPltt(VRAM_E);
    GX_SetBankForOBJ(VRAM_B);
    GX_SetBankForOBJExtPltt(VRAM_F);
    REG_DISPCNT = (REG_DISPCNT & ~SPRITE_MAPPING_MASK) | SPRITE_MAPPING_1D_128K;
    Layer_SetSpriteMapping(LAYER_OBJ, 2);
    REG_BG3CNT = (REG_BG3CNT & BGCNT_KEEP) | BG_256_COLOURS | BG_TILES(1) | BG_MAP(0);
    REG_BG2CNT = (REG_BG2CNT & BGCNT_KEEP) | BG_WIDTH_512 | BG_256_COLOURS | BG_TILES(1)
        | BG_MAP(3);
    REG_BG1CNT = (REG_BG1CNT & BGCNT_KEEP) | BG_WIDTH_512 | BG_TILES(1) | BG_MAP(1);
    REG_BG0CNT = (REG_BG0CNT & BGCNT_KEEP) | BG_TILES(1) | BG_MAP(5);

    GXS_SetGraphicsMode(0);
    GX_SetBankForSubBG(VRAM_C);
    GX_SetBankForSubBGExtPltt(VRAM_H);
    GX_SetBankForSubOBJ(VRAM_D);
    GX_SetBankForSubOBJExtPltt(VRAM_I);
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~SPRITE_MAPPING_MASK) | SPRITE_MAPPING_1D_128K;
    Layer_SetSpriteMapping(LAYER_DB_OBJ, 2);
    REG_DB_BG3CNT = (REG_DB_BG3CNT & BGCNT_KEEP) | BG_256_COLOURS | BG_TILES(1) | BG_MAP(4);
    REG_DB_BG2CNT = (REG_DB_BG2CNT & BGCNT_KEEP) | BG_TILES(1) | BG_MAP(5);
    REG_DB_BG1CNT = (REG_DB_BG1CNT & BGCNT_KEEP) | BG_HEIGHT_512 | BG_TILES(1) | BG_MAP(0);
    REG_DB_BG0CNT = (REG_DB_BG0CNT & BGCNT_KEEP) | BG_HEIGHT_512 | BG_TILES(1) | BG_MAP(2);

    SpriteList_Create(ENGINE_MAIN | ENGINE_SUB);
    Touch_Init();
    CardData_SetWork(&gOv016_GameText);
    CardData_Load(gSave.language);
    GameText_Load(gSave.language);
    Text_LoadHalfWidthFonts(6);
    Text_SetWidthModeForLanguage(gSave.language);
    Ov016_InitMenu(&gOv016_Menu);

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
