#include "ov004_wifi.h"

extern const u8 gOv004_SlotSettingsLineItems[];

void Ov004_UpdateSlotSettingsItem(void) {
    WifiProfile *work;
    int index;

    if ((u8)(gOv004_SlotSettingsItem + 0xf5) <= 2) {
        Ov004_ShowSlotSettingsCursor();
        return;
    }
    work = Ov004_GetProfile();
    index = gOv004_SlotSettingsRow + FX_DivS32(gOv004_SlotSettingsScroll, 29);
    switch (index) {
    case 2:
        if (work->autoAddress) {
            gOv004_SlotSettingsItem = 2;
        } else {
            gOv004_SlotSettingsItem = 3;
        }
        break;
    case 6:
        if (work->autoDns) {
            gOv004_SlotSettingsItem = 7;
        } else {
            gOv004_SlotSettingsItem = 8;
        }
        break;
    default:
        gOv004_SlotSettingsItem = gOv004_SlotSettingsLineItems[index];
        break;
    }
    Ov004_ShowSlotSettingsCursor();
}
