#include "../game/ov004_core.h"

int Ov004_IsRecipeOffered(void) {
    ConnectScene *scene = &gOv004_Scene;

    if (scene->opponentDecided != 0 && scene->opponentChoice == MENU_SEND_RECIPE) {
        return 1;
    }
    return 0;
}
