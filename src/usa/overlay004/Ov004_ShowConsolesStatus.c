#include "../game/ov004_core.h"

void Ov004_ShowConsolesStatus(int status) {
    ConnectScene *scene = &gOv004_Scene;

    if (scene->status == status) {
        return;
    }
    scene->status = status;
    Ov004_ShowStatusText(status + TEXT_STATUS);
}
