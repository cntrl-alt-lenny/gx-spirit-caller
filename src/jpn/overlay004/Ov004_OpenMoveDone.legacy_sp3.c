#include "ov004_wifi.h"

void Ov004_OpenMoveDone(void) {
    Ov004_SetMoveDoneLayerPriorities();
    Ov004_ShowMessage(MSG_MOVE_DONE);
    Ov004_SetScreen(Ov004_FadeInMoveDone);
}
