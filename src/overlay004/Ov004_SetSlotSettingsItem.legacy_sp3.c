#include "ov004_wifi.h"

extern const u8 gOv004_SlotSettingsItemLines[];

void Ov004_SetSlotSettingsItem(int index) {
    gOv004_SlotSettingsItem = index;
    gOv004_SlotSettingsRow = Ov004_GetSlotSettingsRow(gOv004_SlotSettingsItemLines[index]);
    Ov004_ShowSlotSettingsCursor();
}
