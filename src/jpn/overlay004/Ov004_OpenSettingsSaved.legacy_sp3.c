#include "ov004_wifi.h"

void Ov004_OpenSettingsSaved(void) {
    int state;

    Ov004_FreeNetworks();
    Ov004_GetScreenArgs(0, &state);
    Ov004_LoadSettingsSaved();
    Ov004_OpenTopMessage(MSG_ABOUT_TEST, -1, 0);
    if (state != 2) {
        Ov004_ShowSlotSettingsTitle();
    }
    if (state == 1) {
        Ov004_SaveProfile();
    }
    Ov004_SetScreen(Ov004_FadeInSettingsSaved);
}
