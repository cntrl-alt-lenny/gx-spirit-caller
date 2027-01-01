#include "game/ov004_strings.h"
#include "ov004_wifi.h"

void Ov004_FinalizeWh(void) {
    if (gOv004_WhWork->phase == RADIO_IDLE) {
        if (gOv004_WhTrace != 0) {
            gOv004_WhTrace(RADIO_LOG_BIT, gOv004_WhAlreadyIdleText);
        }
        return;
    }
    if (gOv004_WhTrace != 0) {
        gOv004_WhTrace(RADIO_LOG_BIT, gOv004_WhFinalizeText, gOv004_WhWork->phase);
    }
    if (gOv004_WhWork->phase != RADIO_KEYS && gOv004_WhWork->phase != RADIO_PACKETS &&
        gOv004_WhWork->phase != RADIO_LINKED) {
        Ov004_SetWhState(RADIO_WAITING);
        Ov004_ResetWh();
        return;
    }

    Ov004_SetWhState(RADIO_WAITING);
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
    case HOST_WITH_KEYS:
        if (Ov004_EndWhParentKeySharing() == 0) {
            Ov004_ResetWh();
        }
        break;
    case 0:
    case HOST_WITH_PACKETS:
        if (Ov004_EndWhParentMp() == 0) {
            Ov004_ResetWh();
        }
        break;
    }
}
