#include "../game/dwc_data.h"
#include "../game/dwc_match.h"

extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);

void DwcData_HandleMessageHeader(int playerId, void *message, int size) {
    DwcDataPlayer *player = &gDwcDataWork->players[playerId];
    int header[2];
    int type;

    player->previousState = DwcData_GetReceiveState(playerId);
    type = DwcData_GetMessageType(message);
    switch (type) {
    case DWC_MESSAGE_GAME:
        if (size != sizeof(header)) {
            return;
        }
        MI_CpuCopyBytes(message, header, sizeof(header));
        player->messageLength = header[0];
        player->receivedLength = 0;
        if (player->receiveBuffer != 0 && player->receiveBufferSize >= player->messageLength) {
            player->receiveState = DWC_DATA_BODY;
            break;
        }
        player->receiveState = DWC_DATA_DISCARD;
        break;
    case DWC_CONTROL_SYNC:
    case DWC_CONTROL_SYNC_ACK:
    case DWC_CONTROL_SYNC_END:
        player->receiveState = DWC_DATA_CONTROL;
        break;
    }
    player->messageType = type;
}
