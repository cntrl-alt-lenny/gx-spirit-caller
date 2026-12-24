#include "../game/ov004_core.h"

int Ov004_DoFriendChoicesFit(void) {
    ConnectScene *scene = &gOv004_Scene;

    if (scene->opponentDecided != 0) {
        return scene->choice == scene->opponentChoice;
    }
    return 0;
}
