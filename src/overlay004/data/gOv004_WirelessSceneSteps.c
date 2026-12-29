#include "game/ov004_core.h"

/* Init, first screen, update and finish, followed by the terminator. */
SceneStep gOv004_WirelessSceneSteps[5] = {
    (SceneStep)0x021cab44,  /* Ov004_InitWirelessScene */
    (SceneStep)0x021caedc,  /* Ov004_ChooseFirstScreen */
    (SceneStep)0x021cb060,  /* Ov004_RunWirelessScreens */
    (SceneStep)0x021cb290,  /* Ov004_EndWirelessScene */
    0,
};
