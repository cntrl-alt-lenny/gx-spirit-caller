#include "../game/ov004_core.h"

/* Then the last row is "Receive Recipe" instead of "Send Recipe". */
int Ov004_IsRecipeOffered(void) {
    ConnectScene *scene = &gOv004_Scene;

    if (scene->opponentDecided != 0 && scene->opponentChoice == MENU_SEND_RECIPE) {
        return 1;
    }
    return 0;
}
