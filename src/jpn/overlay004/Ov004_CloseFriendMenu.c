#include "ov004_wifi_task.h"

void Ov004_CloseFriendMenu(void) {
    ConnectScene *scene = &gOv004_Scene;

    Ov004_FreeSprites(&gOv004_Scene.sprites);
    scene->isOpponentReady = 0;
    if (scene->nextScreen != SCREEN_MENU) {
        return;
    }
    if (Link_IsHost() != 0) {
        Wifi_EndMatch(func_02032638());
    }
    func_02033868(func_02032638());
}
