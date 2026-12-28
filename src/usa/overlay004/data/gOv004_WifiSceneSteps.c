#include "../../game/scene2d.h"

extern int Ov004_OpenWifiScene(void);
extern int Ov004_UpdateWifiScene(void);
extern int Ov004_CloseWifiScene(void);

/* Ov004_RunWifiScene advances a step on a nonzero return. The null entry ends the scene. */
SceneStep gOv004_WifiSceneSteps[4] = {
    Ov004_OpenWifiScene,
    Ov004_UpdateWifiScene,
    Ov004_CloseWifiScene,
    0,
};
