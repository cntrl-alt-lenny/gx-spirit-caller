#include "ov004_wifi.h"

void Ov004_OpenSystemInfo(void) {
    Ov004_LoadSystemInfo();
    Ov004_ShowTitle(UI_TITLE_INFO);
    Ov004_OpenTopMessage(MSG_ABOUT_INFO, -1, 0);
    Ov004_ShowSystemInfo();
    Ov004_SetScreen(Ov004_FadeInSystemInfo);
}
