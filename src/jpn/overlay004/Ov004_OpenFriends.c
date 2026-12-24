/* JPN: panelMap is at 0x02210378, 0x260 bytes earlier than in EUR. */
#include "../game/ov004_core.h"

extern char gOv004_PathBgIta1_2[];
extern char gOv004_PathBgIta_2[];
extern char gOv004_PathBgIta5_2[];
extern char gOv004_PathBgSita1aw[];
extern char gOv004_PathEdit001n_2[];
extern char gOv004_PathCursor_4[];
extern char gOv004_PathCommSita_4[];
extern const int gOv004_FriendsTexts[4];        /* from TEXT_LIST: what the states of a row say */

void Ov004_OpenFriends(void) {
    ConnectScene *scene = &gOv004_Scene;
    BackgroundLoad panel;
    char path[32];
    BackgroundLoad background;
    BackgroundLoad portraitPalette;
    u16 palette[16];
    BackgroundLoad cursor;
    void *file;
    int i;
    int none;

    Text_SetLanguage(gSave.language);
    REG_DB_BG2CNT = (REG_DB_BG2CNT & ~BGCNT_PRIORITY) | 3;
    REG_DB_BG2OFS = 0;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & BGCNT_KEEP) | BG_WIDTH_512 | BG_TILES(2) | BG_MAP(4);
    MIi_CpuClearFast(0, G2S_GetBG2CharPtr(), TILE_SIZE);
    MIi_CpuClearFast(0, G2S_GetBG2ScrPtr(), 2 * MAP_SIZE);
    file = File_Load(gOv004_PathBgIta1_2, 4, 0);
    GraphicsLoad_Init(&panel);
    panel.file = file;
    panel.layer = LAYER_DB_BG2;
    panel.tileOffset = 0x5040;
    panel.map = (int)gOv004_Scene.panelMap;
    panel.paletteOffset = 4 * PALETTE_SIZE;
    GraphicsLoad_Run(&panel);
    Task_Invoke(file);
    for (i = 0; i < 2; i++) {
        OS_SPrintf(path, gOv004_PathBgIta_2, i != 0 ? 6 : 2);
        file = File_Load(path, 4, 0);
        GraphicsLoad_Init(&panel);
        panel.file = file;
        panel.layer = LAYER_DB_BG2;
        panel.paletteOffset = (i + 5) * PALETTE_SIZE;
        panel.tileOffset = -1;
        panel.map = -1;
        GraphicsLoad_Run(&panel);
        Task_Invoke(file);
    }
    file = File_Load(gOv004_PathBgIta5_2, 4, 0);
    GraphicsLoad_Init(&panel);
    panel.file = file;
    panel.layer = LAYER_DB_BG2;
    panel.tileOffset = 0x7040;
    panel.map = (int)scene->windowMap;
    panel.paletteOffset = 4 * PALETTE_SIZE;
    GraphicsLoad_Run(&panel);
    Task_Invoke(file);
    REG_DB_BG3CNT = (REG_DB_BG3CNT & ~BGCNT_PRIORITY) | 3;
    REG_DB_BG3OFS = 0;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & BGCNT_KEEP) | BG_TILES(1) | BG_MAP(6);
    MIi_CpuClearFast(0, G2S_GetBG3CharPtr(), 0x40);
    file = File_Load(gOv004_PathBgSita1aw, 4, 0);
    GraphicsLoad_Init(&background);
    background.file = file;
    background.layer = LAYER_DB_BG3;
    background.tileOffset = 0x40;
    background.map = 0;
    background.useExtendedPalette = 0;
    background.paletteOffset = 8 * PALETTE_SIZE;
    GraphicsLoad_Run(&background);
    Task_Invoke(file);
    file = File_Load(gOv004_PathEdit001n_2, 4, 0);
    GraphicsLoad_Init(&portraitPalette);
    portraitPalette.file = file;
    portraitPalette.layer = LAYER_DB_OBJ;
    portraitPalette.tileOffset = -1;
    portraitPalette.useExtendedPalette = 1;
    portraitPalette.paletteOffset = 0x400;
    GraphicsLoad_Run(&portraitPalette);
    Task_Invoke(file);
    Palette_MakeGradient(palette, 0x7fff, 0x3128);
    MIi_CpuCopyFast(palette, DB_OBJ_PALETTE(2), PALETTE_SIZE);
    Palette_MakeGradient(palette, 0x3860, 0x779b);
    MIi_CpuCopyFast(palette, DB_OBJ_PALETTE(3), PALETTE_SIZE);
    Ov004_LoadFriendsButton(0);
    SetPlanes(&REG_DB_DISPCNT, PLANE_BG2 | PLANE_BG3, 1);
    for (i = 0; i < 4; i++) {
        Ov004_LoadFriendsText(i + 6, GameText_Get(gOv004_FriendsTexts[i] + TEXT_LIST), 128);
    }
    file = File_Load(gOv004_PathCursor_4, 4, 0);
    GraphicsLoad_Init(&cursor);
    cursor.layer = LAYER_DB_OBJ;
    cursor.tileOffset = 0xc00;
    cursor.file = file;
    cursor.map = 0;
    cursor.paletteOffset = PALETTE_SIZE;
    GraphicsLoad_Run(&cursor);
    MIi_CpuCopyFast(GraphicsFile_GetPalette(file), scene->cursorPalette, PALETTE_SIZE);
    Task_Invoke(file);
    Ov004_LoadSprites(&scene->sprites, gOv004_PathCommSita_4, ENGINE_SUB, 0x8480, 1);
    Fill32(0, scene->drawn, sizeof(scene->drawn));
    i = 0;
    scene->step = i;
    none = i - 1;
    scene->cursor = none;
    scene->pressedRow = none;
    scene->lastPressedRow = none;
    scene->requestPressed = none;
    scene->chosen = none;
    scene->rows = 2;
    scene->isReturnPressed = i;
    scene->isWaiting = i;
    scene->settings[SEARCH_DUEL_TYPE] = i;
    Ov000_InitScrollBar(&scene->scrollBar, 228, 34, 26, 157, 20, 20,
                        scene->rows * (ROW_HEIGHT / SCROLL_STEP), 20);
}
