#include "ov004_wifi.h"

void Ov004_CloseTopMenu(void) {
    Ov004_LockButtonBar();
    Ov004_StartDelay(8);
    Ov004_SetScreen(Ov004_FadeOutTopMenu);
}
