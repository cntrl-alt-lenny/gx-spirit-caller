#include "ov004_wifi.h"

extern char gOv004_WhEndParentFailedText[];

void Ov004_HandleWhParentMpEnded(WirelessReply *result) {
    if (result->error != 0) {
        Ov004_SetWhError(result->error);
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
