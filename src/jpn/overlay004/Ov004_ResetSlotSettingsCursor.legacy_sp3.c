#include "ov004_wifi.h"

void Ov004_ResetSlotSettingsCursor(void) {
    int value;

    Ov004_GetProfile();
    Ov004_GetScreenArgs(0, &value);
    if (value != 0) {
        return;
    }
    gOv004_SlotSettingsScroll = 0;
    gOv004_SlotSettingsItem = 0;
    gOv004_SlotSettingsRow = 0;
}
