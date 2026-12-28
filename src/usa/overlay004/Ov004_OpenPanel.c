#include "../game/ov004_core.h"

extern char gOv004_LevelFormat[];
extern char gOv004_PathEditN_2[], gOv004_PathEdit000n_2[];
extern char gOv004_PathChrNTj_2[], gOv004_PathChrNTe_2[];

void Ov004_OpenPanel(int player) {
    u16 palette[16];
    char levelText[32];
    char path[32];
    GraphicsLoadRequest portrait;
    ConnectScene *scene = &gOv004_Scene;
    int level;
    void *file;

    if (player == PLAYER_SELF) {
        Palette_MakeGradient(palette, 0x7fff, 0x1ce7);
        MIi_CpuCopyFast(palette, OBJ_PALETTE(8), PALETTE_SIZE);
    }
    if (scene->panelSlide[player] > 0) {
        return;
    }
    if (player == PLAYER_SELF) {
        Text_SetLanguage(gSave.nameLanguage);
        Ov004_LoadPanelText(0, gSave_Name);
    } else {
        Text_SetLanguage(gSharedState_NameLanguages[Link_IsHost()]);
        Ov004_LoadPanelText(1, gSharedState_PlayerNames[Link_IsHost()]);
    }
    Text_SetLanguage(gSave.language);
    if (scene->isWifi != 0 && scene->screen == SCREEN_MENU) {
        if (player != PLAYER_SELF) {
            level = gSharedState.opponentLevel;
        } else {
            level = data_0210586c->wifiLevel;
        }
        sprintf(levelText, gOv004_LevelFormat, GameText_Get(TEXT_WIFI_LEVEL), level);
    } else {
        if (player != PLAYER_SELF) {
            level = gSharedState.opponentLevel;
        } else {
            level = data_0210586c->level;
        }
        sprintf(levelText, gOv004_LevelFormat, GameText_Get(TEXT_SCHOOL_LEVEL), level);
    }
    Ov004_LoadPanelText(player + 2, levelText);
    if (gOv004_Scene.isOldGame != 0) {
        if (player == PLAYER_SELF) {
            OS_SPrintf(path, gOv004_PathEditN_2, PORTRAIT(gSave.looks));
        } else if (gSharedState_NameLanguages[Link_IsHost()] == LANGUAGE_JAPANESE) {
            OS_SPrintf(path, gOv004_PathChrNTj_2);
        } else {
            OS_SPrintf(path, gOv004_PathChrNTe_2);
        }
    } else if (player == PLAYER_SELF) {
        OS_SPrintf(path, gOv004_PathEditN_2, PORTRAIT(gSave.looks));
    } else {
        OS_SPrintf(path, gOv004_PathEditN_2, PORTRAIT((int)gSharedState.opponentLooks));
    }
    if (File_Exists(path) == 0) {
        OS_SPrintf(path, gOv004_PathEdit000n_2);
    }
    file = File_Load(path, 4, 0);
    GraphicsLoad_Init(&portrait);
    portrait.file = file;
    portrait.layer = LAYER_OBJ;
    portrait.tileOffset = player * PORTRAIT_SIZE + 0x1400;
    portrait.useExtendedPalette = 1;
    portrait.paletteOffset = player != PLAYER_SELF ? -1 : 0x400;
    GraphicsLoad_Run(&portrait);
    Task_Invoke(file);
    scene->panelSlide[player] = 16;
}
