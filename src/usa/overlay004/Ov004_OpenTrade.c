#include "../game/ov004_core.h"

extern char gOv004_PathBgUeMusen_2[];
extern char gOv004_PathAnimeMusen1_2[], gOv004_PathAnimeMusen2_2[];
extern char gOv004_PathTradeObj[], gOv004_PathBgTrade[], gOv004_PathBgSita1a_2[];
extern char gOv004_PathCursor_2[];
#define NO_CARD_SLOT 20

static inline void LoadCards(ConnectScene *scene) {
    int i, player;

    Ov004_LoadTradeCard(NO_CARD_SLOT, 0);
    for (player = 0; player < PLAYERS; player++) {
        for (i = 0; i < CARD_COUNT(scene, player); i++) {
            Ov004_LoadTradeCard(i + player * TRADE_CARDS, scene->cards[player][i]);
        }
    }
}

/* Loads the trade. With a console with the old game, only the upper screen, the sprites of the
 * lower one and the cards. */
void Ov004_OpenTrade(void) {
    GraphicsLoadRequest upper, lower, background;
    u16 textPalette[16];
    GraphicsLoadRequest cursor;
    u16 palette[16];
    void *file;
    ConnectScene *scene = &gOv004_Scene;
    int i;
    char *tiles;
    char *text;

    for (i = 0; i < PLAYERS; i++) {
        scene->selectedCard[i] = 0;
        scene->hasSelected[i] = 0;
        scene->hasAgreed[i] = 0;
        scene->isOpponentInTrunk = 0;
    }
    scene->cursorColumn = 0;
    scene->cursorRow =
        scene->cardCount[PLAYER_SELF] <= 0 ? TRADE_ROW_BUTTON : TRADE_ROW_THEIRS;
    Ov004_OpenCardView();

    REG_BG3CNT = (REG_BG3CNT & ~BGCNT_PRIORITY) | 3;
    REG_BG3OFS = 0;
    REG_BG3CNT = (REG_BG3CNT & BGCNT_KEEP) | BG_256_COLOURS | BG_TILES(2) | BG_MAP(13);
    GraphicsLoad_Init(&upper);
    upper.file = File_Load(gOv004_PathBgUeMusen_2, 4, 0);
    upper.layer = LAYER_BG3;
    upper.tileOffset = 0x1800;
    upper.map = (int)scene->upperMap;
    upper.extendedSlot = 3;
    upper.useExtendedPalette = 1;
    upper.paletteOffset = 0;
    GraphicsLoad_Run(&upper);
    Task_Invoke(upper.file);
    MIi_CpuCopyFast(scene->upperMap, G2_GetBG3ScrPtr(), 24 * 64);
    GraphicsLoad_Init(&upper);
    upper.file = File_Load(gOv004_PathAnimeMusen1_2, 4, 0);
    upper.layer = LAYER_BG3;
    upper.tileOffset = 0;
    upper.map = (int)scene->windowMap[0];
    upper.extendedSlot = 3;
    upper.useExtendedPalette = 1;
    upper.paletteOffset = EXTENDED_PALETTE_SIZE;
    GraphicsLoad_Run(&upper);
    Task_Invoke(upper.file);
    GraphicsLoad_Init(&upper);
    upper.file = File_Load(gOv004_PathAnimeMusen2_2, 4, 0);
    upper.layer = LAYER_BG3;
    upper.tileOffset = 0xc00;
    upper.map = (int)scene->windowMap[1];
    upper.extendedSlot = 3;
    upper.useExtendedPalette = 1;
    upper.paletteOffset = 2 * EXTENDED_PALETTE_SIZE;
    GraphicsLoad_Run(&upper);
    Task_Invoke(upper.file);
    SetPlanes(&REG_DISPCNT, PLANE_BG3, 1);
    if (gOv004_Scene.isOldGame) {
        scene->fade = 0;
        Ov004_LoadSprites(&scene->sprites, gOv004_PathTradeObj, ENGINE_SUB, 0xc00, 1);
        LoadCards(scene);
        return;
    }

    SetPlanes(&REG_DB_DISPCNT, PLANE_BG0 | PLANE_BG1 | PLANE_BG2, 0);
    REG_DB_BG2CNT = (REG_DB_BG2CNT & ~BGCNT_PRIORITY) | 3;
    REG_DB_BG2OFS = 0;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & BGCNT_KEEP) | BG_256_COLOURS | BG_TILES(3) | BG_MAP(4);
    GraphicsLoad_Init(&lower);
    lower.file = File_Load(gOv004_PathBgTrade, 4, 0);
    lower.layer = LAYER_DB_BG2;
    lower.tileOffset = 0x40;
    lower.map = 0;
    lower.extendedSlot = 2;
    lower.useExtendedPalette = 1;
    lower.paletteOffset = 0;
    GraphicsLoad_Run(&lower);
    Task_Invoke(lower.file);
    REG_DB_BG3CNT = (REG_DB_BG3CNT & ~BGCNT_PRIORITY) | 3;
    REG_DB_BG3OFS = 0;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & BGCNT_KEEP) | BG_TILES(1) | BG_MAP(6);
    MIi_CpuClearFast(0, G2S_GetBG3CharPtr(), 0x40);
    file = File_Load(gOv004_PathBgSita1a_2, 4, 0);
    GraphicsLoad_Init(&background);
    background.file = file;
    LAYER_WORD(background) = (LAYER_WORD(background) & ~0xf) | LAYER_DB_BG3;
    background.tileOffset = 0x40;
    background.map = 0;
    background.paletteOffset = 8 * PALETTE_SIZE;
    GraphicsLoad_Run(&background);
    Task_Invoke(file);

    Palette_MakeGradient(textPalette, 0x7fff, 0x3128);
    MIi_CpuCopyFast(textPalette, DB_BG_PALETTE(0), PALETTE_SIZE);
    Palette_MakeGradient(textPalette, 0x3040, 0x7fff);
    MIi_CpuCopyFast(textPalette, DB_BG_PALETTE(1), PALETTE_SIZE);
    REG_DB_BG1CNT = (REG_DB_BG1CNT & ~BGCNT_PRIORITY) | 2;
    REG_DB_BG1OFS = 0;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & BGCNT_KEEP) | BG_TILES(2) | BG_MAP(2);
    MIi_CpuClearFast(0, G2S_GetBG1ScrPtr(), MAP_SIZE);
    Text_InitArea(&gTextState, 18, 3);
    MIi_CpuClearFast(0, (char *)Vram_GetBankBaseE() + 1 * TILE_SIZE, 18 * 3 * TILE_SIZE);
    Text_SetLanguage(gSharedState_NameLanguages[Wireless_IsParent()]);
    text = gSharedState_PlayerNames[Wireless_IsParent()];
    tiles = Vram_GetBankBaseE();
    Text_DrawWithOutline(&gTextState, text, tiles + 1 * TILE_SIZE,
                  (128 - Text_GetWidth(text, 12)) / 2 + 1, 1, 12);
    Text_WriteMap(&gTextState, (u16 *)G2S_GetBG1ScrPtr() + MAP_AT(15, 1), 1, 0);
    Text_InitArea(&gTextState, 18, 3);
    MIi_CpuClearFast(0, (char *)Vram_GetBankBaseE() + 55 * TILE_SIZE, 18 * 3 * TILE_SIZE);
    Text_SetLanguage(gSave.nameLanguage);
    text = (char *)(int)gSave_Name;     /* without the casts the code differs */
    tiles = Vram_GetBankBaseE();
    Text_DrawWithOutline(&gTextState, text, tiles + 55 * TILE_SIZE,
                  (128 - Text_GetWidth(text, 12)) / 2 + 3, 5, 12);
    Text_WriteMap(&gTextState, (u16 *)G2S_GetBG1ScrPtr() + MAP_AT(1, 20), 55, 0);
    Text_SetLanguage(gSave.language);
    Ov004_ShowTradeText(TRADE_HELP_TEXT(scene->cursorRow));
    SetPlanes(&REG_DB_DISPCNT, PLANE_BG1 | PLANE_BG2 | PLANE_BG3, 1);

    file = File_Load(gOv004_PathCursor_2, 4, 0);
    GraphicsLoad_Init(&cursor);
    cursor.file = file;
    cursor.layer = LAYER_DB_OBJ;
    cursor.tileOffset = 0;
    cursor.map = 0;
    cursor.paletteOffset = PALETTE_SIZE;
    GraphicsLoad_Run(&cursor);
    MIi_CpuCopyFast(GraphicsFile_GetPalette(file), scene->cursorPalette, PALETTE_SIZE);
    Task_Invoke(file);
    Ov004_LoadSprites(&scene->sprites, gOv004_PathTradeObj, ENGINE_SUB, 0xc80, 1);
    Palette_MakeGradient(palette, 0x3040, 0x7fff);
    MIi_CpuCopyFast(palette, DB_OBJ_PALETTE(2), PALETTE_SIZE);
    Ov004_LoadTradeText(0, GameText_Get(TEXT_FROM_TRUNK));
    LoadCards(scene);
    Ov004_DarkenTradeRow(1);
}
