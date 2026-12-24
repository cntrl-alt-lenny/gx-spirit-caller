#include "ov004_wifi.h"

void Ov004_OpenChangesSaved(void) {
    Ov004_LoadChangesSaved();
    Ov004_ShowSlotSettingsTitle();
    Ov004_SaveProfile();
    Ov004_SetScreen(Ov004_FadeInChangesSaved);
}
