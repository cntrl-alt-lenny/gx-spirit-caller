/* USA: the address at offset 0x3000 in the scene is 0x0220e2a0, 0x260 earlier than in EUR. */
#include "../game/ov004_core.h"

extern char gOv004_PathBgSita2a[], gOv004_PathBgSita2b[], gOv004_PathBgSita1b[];
extern char gOv004_PathCommSita_2[];
#define TITLE_OLD_GAME 43
#define OLD_GAME_CLOTHES 0x800              /* Save.clothesAndDisks */
#define OLD_GAME_DISK 0x800000

/* For the first link with "Nightmare Troubadour" the player gets a title, clothes and a disk. */
void Ov004_OpenMenu(void) {
    u16 palette[16];
    BackgroundLoad frame;
    BackgroundLoad background;
    u16 packet;
    ConnectScene *menu;
    int friend;
    char *tiles;
    void *file;
    ConnectScene *scene = &gOv004_Scene;

    gOv004_Scene.panelSlide[PLAYER_SELF] = gOv004_Scene.panelSlide[PLAYER_OPPONENT] = 0;
    if (gOv004_Scene.friendsChanged) {
        friend = Ov004_StoreOpponent(&scene->opponent);
        gSharedState.opponentFriend = friend;
        if (friend >= 0) {
            func_0208e2f4(&REG_DB_BLDCNT, PLANE_BG2 | PLANE_BG3 | PLANE_OBJ, -16);
            GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, 0);
            Ov004_LoadDialog(&gOv004_Dialog);
            Ov004_OpenDialog(&gOv004_Dialog, GameText_Get(TEXT_SAVING), DIALOG_AT_ONCE);
            Save_WriteFriends(scene->friends);
            Ov004_CloseDialog(&gOv004_Dialog);
            GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, -16);
            REG_DB_BLDCNT = 0;
        }
        scene->friendsChanged = 0;
    }
    Ov004_OpenUpperScreen();
    Ov004_OpenPanel(PLAYER_SELF);
    SetPlanes(&REG_DB_DISPCNT, PLANE_BG0 | PLANE_BG1 | PLANE_BG2 | PLANE_BG3, 0);
    Palette_MakeGradient(palette, 0x3860, 0x779b);
    MIi_CpuCopyFast(palette, DB_BG_PALETTE(0), PALETTE_SIZE);

    REG_DB_BG2CNT = (REG_DB_BG2CNT & ~BGCNT_PRIORITY) | 1;
    REG_DB_BG2OFS = 0;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & BGCNT_KEEP) | BG_TILES(2) | BG_MAP(4);
    MIi_CpuClearFast(0, G2S_GetBG2CharPtr(), TILE_SIZE);
    MIi_CpuClearFast(0, G2S_GetBG2ScrPtr(), MAP_SIZE);
    if (gOv004_Scene.isOldGame) {
        REG_DB_BG2CNT = (REG_DB_BG2CNT & ~BGCNT_PRIORITY) | 2;
        file = File_Load(gOv004_PathBgSita2b, 4, 0);
        GraphicsLoad_Init(&frame);
        frame.file = file;
        frame.layer = LAYER_DB_BG2;
        frame.tileOffset = 0x40;
        frame.map = 0;
        frame.paletteOffset = 8 * PALETTE_SIZE;
        GraphicsLoad_Run(&frame);
        Task_Invoke(file);
    }
    REG_DB_BG3CNT = (REG_DB_BG3CNT & ~BGCNT_PRIORITY) | 3;
    REG_DB_BG3OFS = 0;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & BGCNT_KEEP) | BG_256_COLOURS | BG_TILES(1) | BG_MAP(6);
    MIi_CpuClearFast(0, G2S_GetBG3CharPtr(), 0x40);
    if (gOv004_Scene.isOldGame) {
        file = File_Load(gOv004_PathBgSita2a, 4, 0);
    } else {
        file = File_Load(gOv004_PathBgSita1b, 4, 0);
    }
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
    Ov004_LoadSprites(&scene->sprites, gOv004_PathCommSita_2, ENGINE_SUB, 0xc00, 1);
    Ov004_LoadDialog(&gOv004_Dialog);

    menu = &gOv004_Scene;
    if (menu->isOldGame == 0) {
        int i;

        Text_InitArea(&gTextState, 20, 12);
        tiles = (char *)G2S_GetBG2CharPtr() + 241 * TILE_SIZE;
        MIi_CpuClearFast(0, tiles, 20 * 12 * TILE_SIZE);
        for (i = 0; i < 4; i++) {
            const char *text = GameText_Get(i + TEXT_MENU);
            int x = (160 - Text_GetWidth(text, 12)) / 2;

            if (x <= 0) {
                x = 0;
            }
            Text_Draw(&gTextState, text, tiles, x + 1, 3 + 26 * i, 12);
        }
        Text_WriteMap(&gTextState, (u16 *)G2S_GetBG2ScrPtr() + MAP_AT(6, 8), 241, 0);
    }
    menu->isChoicePressed = menu->decided = menu->opponentDecided = menu->isOpponentReady =
        menu->choice = menu->opponentChoice = menu->canReceiveRecipe = 0;
    menu->status = -1;
    Ov004_ShowStatusText(TEXT_PLEASE_WAIT);
    packet = PACKET_READY;
    Link_Send(CHANNEL_MENU, &packet, sizeof(packet));
    if (scene->isOldGame) {
        if (gSave.clothesAndDisks & OLD_GAME_DISK) {
            return;
        }
        PlayerTitle_Unlock(TITLE_OLD_GAME);
        gSave.clothesAndDisks |= OLD_GAME_CLOTHES;
        gSave.clothesAndDisks |= OLD_GAME_DISK;
        func_0208e2f4(&REG_DB_BLDCNT, PLANE_BG2 | PLANE_BG3 | PLANE_OBJ, -16);
        GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, 0);
        Ov004_OpenDialog(&gOv004_Dialog, GameText_Get(TEXT_SAVING), DIALOG_AT_ONCE);
        Save_Write();
        Ov004_CloseDialog(&gOv004_Dialog);
        GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, -16);
        REG_DB_BLDCNT = 0;
    } else {
        Ov004_OpenDialog(&gOv004_Dialog, GameText_Get(TEXT_WAITING_FOR_RESPONSE),
                         DIALOG_NO_BUTTON);
    }
}
