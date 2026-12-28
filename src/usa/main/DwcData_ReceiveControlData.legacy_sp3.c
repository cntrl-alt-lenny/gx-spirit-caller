#include "../game/dwc_match.h"

/* A control message's body: passes it to the matching. */
void DwcData_ReceiveControlData(int playerId, unsigned char *data, int size) {
    DwcDataPlayer *player = DwcData_GetPlayerSlot(playerId);
    player->receiveState = player->previousState;
    unsigned short type = player->messageType;
    switch (type) {
    case DWC_CONTROL_SYNC:
    case DWC_CONTROL_SYNC_ACK:
    case DWC_CONTROL_SYNC_END:
        DwcMatch_HandleControlData(playerId, type, data);
        break;
    default:
        return;
    }
}
