/* JPN: cursorPalette is at 0x02211178, 0x260 bytes earlier than in EUR. */
#include "../game/ov004_core.h"

extern char gOv004_PathBgSita1aw256[];
extern char gOv004_PathBgWifi[];
extern char gOv004_PathCursor_3[];
extern char gOv004_PathWifi[];

void Ov004_OpenSearch(void) {
    BackgroundLoad background, buttons, cursor;
    u16 palette[16];
    ConnectScene *scene = &gOv004_Scene;
    void *file;
    int i;
    char *text;
    int isForbidden;
    u32 planes;

    scene->panelSlide[PLAYER_OPPONENT] = 0;
    scene->panelSlide[PLAYER_SELF] = 0;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & ~BGCNT_PRIORITY) | 3;
    REG_DB_BG3OFS = 0;
    REG_DB_BG3CNT =
        (REG_DB_BG3CNT & BGCNT_KEEP) | BG_256_COLOURS | BG_WIDTH_512 | BG_TILES(1) | BG_MAP(6);
    MIi_CpuClearFast(0, G2S_GetBG3CharPtr(), 0x40);
    file = File_Load(gOv004_PathBgSita1aw256, 4, 0);
    GraphicsLoad_Init(&background);
    background.file = file;
    background.layer = LAYER_DB_BG3;
    background.tileOffset = 0x40;
    background.map = 0;
    background.useExtendedPalette = 1;
    background.extendedSlot = 3;
    background.paletteOffset = EXTENDED_PALETTE_SIZE;
    GraphicsLoad_Run(&background);
    Task_Invoke(file);
    file = File_Load(gOv004_PathBgWifi, 4, 0);
    GraphicsLoad_Init(&buttons);
    buttons.file = file;
    buttons.width = 64;
    LAYER_WORD(buttons) = (LAYER_WORD(buttons) & ~0xf) | LAYER_DB_BG3;
    buttons.tileOffset = 0x440;
    buttons.x = 32;
    buttons.map = 0;
    buttons.useExtendedPalette = 1;
    buttons.extendedSlot = 3;
    buttons.paletteOffset = 2 * EXTENDED_PALETTE_SIZE;
    GraphicsLoad_Run(&buttons);
    Task_Invoke(file);
    planes = (REG_DB_DISPCNT & PLANES_MASK) >> 8;
    REG_DB_DISPCNT =
        (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES((planes & ~PLANE_BG2) | PLANE_BG3);
    file = File_Load(gOv004_PathCursor_3, 4, 0);
    GraphicsLoad_Init(&cursor);
    cursor.file = file;
    cursor.layer = LAYER_DB_OBJ;
    cursor.tileOffset = 0xc00;
    cursor.map = 0;
    cursor.paletteOffset = PALETTE_SIZE;
    GraphicsLoad_Run(&cursor);
    MIi_CpuCopyFast(GraphicsFile_GetPalette(file), gOv004_Scene.cursorPalette, PALETTE_SIZE);
    Task_Invoke(file);
    Ov004_LoadSprites(&gOv004_Scene.sprites, gOv004_PathWifi, ENGINE_SUB, 0x3080, 2);
    Palette_MakeGradient(palette, 0x3040, 0x6a71);
    MIi_CpuCopyFast(palette, DB_OBJ_PALETTE(2), PALETTE_SIZE);
    Palette_MakeGradient(palette, 0x7fff, 0x5500);
    MIi_CpuCopyFast(palette, DB_OBJ_PALETTE(3), PALETTE_SIZE);
    for (i = 0; i < SEARCH_ROWS; i++) {
        text = GameText_Get(i + TEXT_SEARCH_MENU);
        Ov004_LoadSearchText(i, text, 192);
        scene->settings[i] = 0;
    }
    scene->cursor = 0;
    if (scene->step > STEP_SEARCH_WAIT) {
        scene->step = STEP_SEARCH_MENU;
    }
    isForbidden = Ov004_HasForbiddenCard();
    scene->hasForbiddenCard = isForbidden;
    scene->settings[SEARCH_LIMIT] = isForbidden;
    scene->isWaiting = 0;
    Ov004_ShowStatusText(0);
}
