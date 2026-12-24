#include "../game/ov004_core.h"

void Ov004_CloseSearch(void) {
    ConnectScene *scene = &gOv004_Scene;

    if (scene->chosen != 0) {
        Wireless_SetActivity(scene->settings[SEARCH_DUEL_TYPE] + LINK_DUEL);
    }
    Ov004_FreeSprites(&scene->sprites);
}
