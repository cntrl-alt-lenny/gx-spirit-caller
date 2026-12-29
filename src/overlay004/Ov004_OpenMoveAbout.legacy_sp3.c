#include "ov004_wifi.h"

void Ov004_OpenMoveAbout(void) {
    Ov004_SetMoveAboutLayerPriorities();
    Ov004_ShowMessage(MSG_MOVE_ABOUT);
    Ov004_SetScreen(Ov004_FadeInMoveAbout);
}
