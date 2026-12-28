#include <nitro/os_time.h>

#include "../game/dwc_match.h"

extern int DwcData_BeginReliableSend(int type, int playerId, void *data, int size);

/* Sends one of the messages DWC_CONTROL_... and notes the time. DwcMatch_HandleControlData reads
 * them. */
void DwcMatch_SendControlData(int playerId, int kind) {
    unsigned char data[8];
    unsigned char i;
    DwcMatchWork *work;

    switch (kind) {
    case DWC_CONTROL_SYNC:
        if (playerId == DWC_MATCH->playerIds[DWC_MATCH->peerCount]) {
            data[0] = 1;
        } else {
            data[0] = 0;
        }
        for (i = 1; i <= DWC_MATCH->peerCount; i++) {
            if (playerId == DWC_MATCH->playerIds[i]) {
                data[1] = i;
                data[2] = playerId;
                break;
            }
        }
        break;
    case DWC_CONTROL_SYNC_ACK:
        data[0] = DWC_MATCH->latency;
        data[1] = DWC_MATCH->latency >> 8;
        break;
    }
    DwcData_BeginReliableSend(kind, playerId, data, 4);
    work = DWC_MATCH;
    work->controlTick = OS_GetTick();
}
