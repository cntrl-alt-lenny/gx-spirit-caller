/* USA: sprites is at 0x02211230, 0x260 bytes earlier than in EUR. */
#include "ov004_wifi_task.h"

void Ov004_CloseFriendMenu(void) {
    ConnectScene *scene = &gOv004_Scene;

    Ov004_FreeSprites(&gOv004_Scene.sprites);
    scene->isOpponentReady = 0;
    if (scene->nextScreen != SCREEN_MENU) {
        return;
    }
    if (Link_IsHost() != 0) {
        func_02033814(func_02032638());
    }
    func_02033868(func_02032638());
}
