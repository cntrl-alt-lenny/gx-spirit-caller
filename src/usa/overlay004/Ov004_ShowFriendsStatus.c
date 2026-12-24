#include "../game/ov004_core.h"

void Ov004_ShowFriendsStatus(int status) {
    ConnectScene *scene = &gOv004_Scene;

    if (scene->status != status) {
        scene->status = status;
        if (status != STATUS_NONE) {
            Ov004_ShowStatusText(status + TEXT_STATUS);
        }
    }
}
