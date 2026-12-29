#include "../../game/ov004_wifi_scene.h"
#include "../../game/scene2d.h"

/* Ov004_RunWifiScene advances a step on a nonzero return. The null entry ends the scene. */
SceneStep gOv004_WifiSceneSteps[4] = {
    Ov004_OpenWifiScene,
    Ov004_UpdateWifiScene,
    Ov004_CloseWifiScene,
    0,
};
