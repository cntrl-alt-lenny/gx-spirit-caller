#include "ov004_wifi_task.h"

void Ov004_TakeOpponentData(int index, const char *packet) {
    ConnectScene *scene = &gOv004_Scene;

    func_02094688(packet + 2, &gOv004_Scene.opponent, sizeof(Friend));
    gSharedState_NameLanguages[index] = gOv004_Scene.opponent.nameLanguage;
    gSharedState.opponentLooks = gOv004_Scene.opponent.looks;
    gSharedState.opponentLevel =
        scene->screen == SCREEN_MENU ? scene->opponent.wifiLevel : scene->opponent.level;
    strcpy(gSharedState_PlayerNames[index], scene->opponent.name);
    scene->opponent.lastMet = Save_NextLastMetNumber();
}
