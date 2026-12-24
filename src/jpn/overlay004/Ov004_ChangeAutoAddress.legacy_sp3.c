#include "ov004_wifi.h"

void Ov004_ChangeAutoAddress(int index) {
    WifiProfile *profile = Ov004_GetProfile();
    int value;

    if (profile->autoAddress == index) {
        return;
    }
    if (index != 0) {
        value = gOv004_SlotSettings->autoDns != 0;
    } else {
        gOv004_SlotSettings->autoDns = profile->autoDns;
        value = 0;
    }
    Ov004_SetAutoAddress(index);
    Ov004_SetAutoDns(value);
    Ov004_DrawSlotSettings();
}
