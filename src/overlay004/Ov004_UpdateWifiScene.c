#include "game/ov004_wifi_scene.h"
#include "ov004_wifi_task.h"

int Ov004_UpdateWifiScene(void) {
    ConnectScene *scene = &gOv004_Scene;

    if (scene->nextScreen != scene->screen) {
        if (scene->fade < 16) {
            scene->fade++;
        }
    } else {
        if (scene->fade != 0) {
            scene->fade--;
        }
    }
    switch (scene->screen) {
    case SCREEN_MENU:
        Ov004_RunSearch();
        break;
    case SCREEN_LIST:
        Ov004_RunFriends();
        break;
    case SCREEN_FRIEND_MENU:
        Ov004_RunFriendMenu();
        break;
    }
    Ov004_ReadWifiPacket();
    Ov004_UpdateDialog(&gOv004_Dialog);
    Ov004_DrawDialogButtons(&gOv004_Dialog);
    Ov004_DrawSignalAndLinkAnimations();
    Ov004_DrawPlayerPanels();
    scene->frame++;
    SpriteList_Send(ENGINE_MAIN);
    SpriteList_Send(ENGINE_SUB);
    SpriteList_Clear(ENGINE_MAIN);
    SpriteList_Clear(ENGINE_SUB);
    GXx_SetMasterBrightness_((u16 *)&REG_MASTER_BRIGHT, -scene->fade);
    GXx_SetMasterBrightness_((u16 *)&REG_DB_MASTER_BRIGHT, -scene->fade);
    if (scene->fade == 16) {
        switch (scene->screen) {
        case SCREEN_MENU:
            Ov004_CloseSearch();
            break;
        case SCREEN_LIST:
            Ov004_CloseFriends();
            break;
        case SCREEN_FRIEND_MENU:
            Ov004_CloseFriendMenu();
            break;
        }
        scene->lastScreen = scene->screen;
        scene->screen = scene->nextScreen;
        switch (scene->screen) {
        case SCREEN_MENU:
            Ov004_OpenSearch();
            break;
        case SCREEN_LIST:
            Ov004_OpenFriends();
            break;
        case SCREEN_FRIEND_MENU:
            Ov004_OpenFriendMenu();
            break;
        default:
            return 1;
        }
    }
    return 0;
}
