#include "../../game/ov004_core.h"

extern int Ov004_InitWirelessScene(void);
extern int Ov004_ChooseFirstScreen(void);
extern int Ov004_RunWirelessScreens(void);
extern int Ov004_EndWirelessScene(void);

/* Init, first screen, update and finish, followed by the terminator. */
SceneStep gOv004_WirelessSceneSteps[5] = {
    Ov004_InitWirelessScene,
    Ov004_ChooseFirstScreen,
    Ov004_RunWirelessScreens,
    Ov004_EndWirelessScene,
    0,
};
