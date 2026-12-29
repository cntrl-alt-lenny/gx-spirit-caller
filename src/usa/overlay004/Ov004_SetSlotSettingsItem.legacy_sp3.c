#include "ov004_wifi.h"

void Ov004_SetSlotSettingsItem(int index) {
    gOv004_SlotSettingsItem = index;
    /* The stylus also passes button codes 11..13. The last two read past the label. */
    gOv004_SlotSettingsRow = Ov004_GetSlotSettingsRow(
        *(const u8 *)((u32)gOv004_SlotSettingsItemLines + index));
    Ov004_ShowSlotSettingsCursor();
}
