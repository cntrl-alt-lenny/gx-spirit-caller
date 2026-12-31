#include "../game/ov004_strings.h"
#include "ov004_wifi.h"

void Ov004_HandleWhParentMpEnded(WmEvent *event) {
    if (event->head.error != 0) {
        Ov004_SetWhError(event->head.error);
        Ov004_ResetWh();
        return;
    }
    if (Ov004_EndWhParent() != 0) {
        return;
    }
    if (gOv004_WhTrace != 0) {
        gOv004_WhTrace(RADIO_LOG_BIT, gOv004_WhEndParentFailedText);
    }
    Ov004_ResetWh();
}
