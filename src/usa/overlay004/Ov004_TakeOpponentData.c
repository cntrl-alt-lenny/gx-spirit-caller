/* USA: opponent is at 0x0220ef74, 0x260 bytes earlier than in EUR. */
#include "ov004_wifi_task.h"

void Ov004_TakeOpponentData(int index, const char *packet) {
    ConnectScene *scene = &gOv004_Scene;

    func_02094688(packet + 2, &gOv004_Scene.opponent, sizeof(Friend));
    data_02104b98[index] = gOv004_Scene.opponent.nameLanguage;
    gSharedState.opponentLooks = gOv004_Scene.opponent.looks;
    gSharedState.opponentLevel =
        scene->screen == SCREEN_MENU ? scene->opponent.wifiLevel : scene->opponent.level;
    strcpy(data_02104b9a[index], scene->opponent.name);
    scene->opponent.lastMet = func_02007218();
}
