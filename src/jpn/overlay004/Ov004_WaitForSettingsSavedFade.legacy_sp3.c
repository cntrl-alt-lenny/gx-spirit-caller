#include "ov004_wifi.h"
#include "ov004_setup_tables.h"

void Ov004_WaitForSettingsSavedFade(void) {
    UiSavedMessages table = gOv004_SettingsSavedMessages;
    int choice;

    if (Ov004_IsFadeOrDelayRunning(UI_TOP)) {
        return;
    }
    if (Ov004_IsFadeOrDelayRunning(UI_BOTTOM)) {
        return;
    }
    Ov004_GetScreenArgs(0, &choice);
    Ov004_OpenSetupDialog(table.id[choice], 1, 1, -1, 0);
    Ov004_SetScreen(Ov004_RunSettingsSaved);
}
