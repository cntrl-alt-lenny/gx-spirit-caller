#include "ov004_wifi.h"

/* The title for the settings of the connection being set up. */
void Ov004_ShowSlotSettingsTitle(void) {
    Ov004_ShowTitle(Ov004_GetProfile()->slot + UI_TITLE_SETTINGS_1);
}
