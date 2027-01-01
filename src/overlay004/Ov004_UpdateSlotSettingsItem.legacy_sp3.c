#include "ov004_wifi.h"

void Ov004_UpdateSlotSettingsItem(void) {
    WifiProfile *work;
    int index;

    /* one of the three buttons (+ 0xf5 is - 11) */
    if ((u8)(gOv004_SlotSettingsItem + 0xf5) <= 2) {
        Ov004_ShowSlotSettingsCursor();
        return;
    }
    work = Ov004_GetProfile();
    index = gOv004_SlotSettingsRow + FX_DivS32(gOv004_SlotSettingsScroll, SLOT_ROW_HEIGHT);
    switch (index) {
    case SLOT_LINE_AUTO_ADDRESS:
        if (work->autoAddress) {
            gOv004_SlotSettingsItem = SLOT_ITEM_AUTO_ADDRESS;
        } else {
            gOv004_SlotSettingsItem = SLOT_ITEM_AUTO_ADDRESS + 1;
        }
        break;
    case SLOT_LINE_AUTO_DNS:
        if (work->autoDns) {
            gOv004_SlotSettingsItem = SLOT_ITEM_AUTO_DNS;
        } else {
            gOv004_SlotSettingsItem = SLOT_ITEM_AUTO_DNS + 1;
        }
        break;
    default:
        gOv004_SlotSettingsItem = gOv004_SlotSettingsLineItems.values[index];
        break;
    }
    Ov004_ShowSlotSettingsCursor();
}
