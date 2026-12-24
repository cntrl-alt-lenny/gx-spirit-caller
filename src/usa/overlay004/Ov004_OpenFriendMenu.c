/* USA: sprites is at 0x02211230, 0x260 bytes earlier than in EUR. */
#include "../game/ov004_core.h"

extern char gOv004_PathBgSita1bw[];
extern char gOv004_PathCommSita_3[];

void Ov004_OpenFriendMenu(void) {
    u16 palette[16];
    BackgroundLoad background;
    void *file;
    char *tiles;
    int i;
    ConnectScene *scene = &gOv004_Scene;
    SpriteSheet *sheet = &gOv004_Scene.sprites;

    Ov004_OpenPanel(PLAYER_SELF);
    SetPlanes(&REG_DB_DISPCNT, PLANE_BG0 | PLANE_BG1 | PLANE_BG2 | PLANE_BG3, 0);
    Palette_MakeGradient(palette, 0x3860, 0x779b);
    MIi_CpuCopyFast(palette, DB_BG_PALETTE(0), PALETTE_SIZE);
    REG_DB_BG2CNT = (REG_DB_BG2CNT & ~BGCNT_PRIORITY) | 1;
    REG_DB_BG2OFS = 0;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & BGCNT_KEEP) | BG_TILES(2) | BG_MAP(4);
    MIi_CpuClearFast(0, G2S_GetBG2CharPtr(), TILE_SIZE);
    MIi_CpuClearFast(0, G2S_GetBG2ScrPtr(), MAP_SIZE);
    REG_DB_BG3CNT = (REG_DB_BG3CNT & ~BGCNT_PRIORITY) | 3;
    REG_DB_BG3OFS = 0;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & BGCNT_KEEP) | BG_256_COLOURS | BG_TILES(1) | BG_MAP(6);
    MIi_CpuClearFast(0, G2S_GetBG3CharPtr(), 0x40);
    file = File_Load(gOv004_PathBgSita1bw, 4, 0);
    GraphicsLoad_Init(&background);
    background.file = file;
    background.layer = LAYER_DB_BG3;
    background.tileOffset = 0x40;
    background.map = 0;
    background.extendedSlot = 3;
    background.useExtendedPalette = 1;
    background.paletteOffset = 0;
    GraphicsLoad_Run(&background);
    Task_Invoke(file);
    SetPlanes(&REG_DB_DISPCNT, PLANE_BG2 | PLANE_BG3, 1);
    Ov004_LoadSprites(sheet, gOv004_PathCommSita_3, ENGINE_SUB, 0xc00, 1);
    Ov004_LoadDialog(&gOv004_Dialog);
    Text_InitArea(&gTextState, 20, 12);
    tiles = (char *)G2S_GetBG2CharPtr() + 241 * TILE_SIZE;
    MIi_CpuClearFast(0, tiles, 20 * 12 * TILE_SIZE);
    for (i = 0; i < FRIEND_MENU_ROWS; i++) {
        char *text = GameText_Get(i + TEXT_MENU);
        int x = (160 - Text_GetWidth(text, 12)) / 2;

        if (x <= 0) {
            x = 0;
        }
        Text_Draw(&gTextState, text, tiles, x + 1, 29 + FRIEND_MENU_ROW_HEIGHT * i, 12);
    }
    Text_WriteMap(&gTextState, (u16 *)((char *)G2S_GetBG2ScrPtr() + MAP_AT(6, 8) * 2), 241, 0);
    scene->canReceiveRecipe = 0;
    scene->opponentChoice = 0;
    scene->choice = 0;
    scene->opponentDecided = 0;
    scene->decided = 0;
    scene->isChoicePressed = 0;
    scene->status = -1;
    if (scene->isOpponentReady) {
        Ov004_OpenPanel(PLAYER_OPPONENT);
        Ov004_ShowStatusText(TEXT_SELECT_ACTION);
        scene->step = STEP_MENU;
    } else {
        Ov004_ShowStatusText(TEXT_PLEASE_WAIT);
        scene->step = STEP_MENU_START;
        Ov004_OpenDialog(&gOv004_Dialog, GameText_Get(TEXT_WAITING_FOR_RESPONSE),
                         DIALOG_NO_BUTTON);
    }
}
