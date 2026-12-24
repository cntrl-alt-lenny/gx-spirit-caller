#include "ov004_wifi.h"

extern const char gOv004_WhAlreadyIdleText[];
extern const char gOv004_WhFinalizeText[];

void Ov004_FinalizeWh(void) {
    if (gOv004_WhWork->phase == 1) {
        if (gOv004_WhTrace != 0) {
            gOv004_WhTrace(RADIO_LOG_BIT, gOv004_WhAlreadyIdleText);
        }
        return;
    }
    if (gOv004_WhTrace != 0) {
        gOv004_WhTrace(RADIO_LOG_BIT, gOv004_WhFinalizeText, gOv004_WhWork->phase);
    }
    if (gOv004_WhWork->phase != 6 && gOv004_WhWork->phase != 5 && gOv004_WhWork->phase != 4) {
        Ov004_SetWhState(3);
        Ov004_ResetWh();
        return;
    }

    Ov004_SetWhState(3);
    switch (gOv004_WhWork->linkMode) {
    case 3:
        if (Ov004_EndWhChildKeySharing() == 0) {
            Ov004_ResetWh();
        }
        break;
    case 1:
    case 5:
        if (Ov004_EndWhChildMp() == 0) {
            Ov004_ResetWh();
        }
        break;
    case 2:
        if (Ov004_EndWhParentKeySharing() == 0) {
            Ov004_ResetWh();
        }
        break;
    case 0:
    case 4:
        if (Ov004_EndWhParentMp() == 0) {
            Ov004_ResetWh();
        }
        break;
    }
}
