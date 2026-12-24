#include "ov004_wifi.h"

typedef struct {
    int id[3];
} MessageTable;

extern MessageTable gOv004_SettingsSavedMessages;

void Ov004_WaitForSettingsSavedFade(void) {
    MessageTable table = gOv004_SettingsSavedMessages;
    int choice;

    if (Ov004_IsFading(UI_TOP)) {
        return;
    }
    if (Ov004_IsFading(UI_BOTTOM)) {
        return;
    }
    Ov004_GetScreenArgs(0, &choice);
    Ov004_OpenSetupDialog(table.id[choice], 1, 1, -1, 0);
    Ov004_SetScreen(Ov004_RunSettingsSaved);
}
