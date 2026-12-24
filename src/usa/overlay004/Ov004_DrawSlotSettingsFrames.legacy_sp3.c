#include "ov004_wifi.h"

/* Draws the frame of one item of the list; a choice between yes and no has
 * two. */
void Ov004_DrawSlotSettingsFrames(int item, int row) {
    WifiProfile *profile = Ov004_GetProfile();
    int kind;
    int look;
    int otherKind;
    int otherLook;

    switch (item) {
    case 0:
    case 1:
        kind = 0;
        look = 0;
        if (!Ov004_IsSlotSettingsItemEnabled(0)) {
            look = 2;
        }
        break;
    case 2:
        look = otherLook = 0;
        if (profile->autoAddress) {
            kind = 1;
            otherKind = 4;
        } else {
            kind = 2;
            otherKind = 3;
        }
        if (gOv004_SlotSettings->litTimers[0]) {
            look = 1;
        }
        if (gOv004_SlotSettings->litTimers[1]) {
            otherLook = 1;
        }
        Ov004_SetSlotSettingsFrame(otherKind, otherLook, row);
        break;
    case 3:
    case 4:
    case 5:
        kind = 0;
        if (profile->autoAddress) {
            look = 2;
        } else {
            look = 0;
        }
        break;
    case 6:
        look = otherLook = 0;
        if (profile->autoDns) {
            kind = 1;
            otherKind = 4;
        } else {
            if (!profile->autoAddress) {
                look = 2;
            }
            kind = 2;
            otherKind = 3;
        }
        if (gOv004_SlotSettings->litTimers[2]) {
            look = 1;
        }
        if (gOv004_SlotSettings->litTimers[3]) {
            otherLook = 1;
        }
        Ov004_SetSlotSettingsFrame(otherKind, otherLook, row);
        break;
    case 7:
    case 8:
        kind = 0;
        if (profile->autoDns) {
            look = 2;
        } else {
            look = 0;
        }
        break;
    default:
        kind = 0;
        look = 2;
        break;
    }
    Ov004_SetSlotSettingsFrame(kind, look, row);
}
