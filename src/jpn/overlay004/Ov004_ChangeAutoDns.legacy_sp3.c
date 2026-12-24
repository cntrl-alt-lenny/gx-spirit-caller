#include "ov004_wifi.h"

void Ov004_ChangeAutoDns(int value) {
        int current = Ov004_GetProfile()->autoDns;

    if (current == value) {
        return;
    }
    gOv004_SlotSettings->autoDns = value;
    Ov004_SetAutoDns(value);
    Ov004_DrawSlotSettings();
}
