#include "../game/scene.h"
#include "ov004_wifi_task.h"

extern SceneStep gOv004_WifiSceneSteps[];

int Ov004_RunWifiScene(void) {
    SceneStep step;

    step = gOv004_WifiSceneSteps[gSharedState.step];
    if (step != 0) {
        if (step() != 0) {
            gSharedState.step++;
        }
        return 0;
    }
    return 1;
}
