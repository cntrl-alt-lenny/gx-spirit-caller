#include "../game/dwc_match.h"

extern unsigned char Dwc_GetConnectionPlayerId(void *connection);
extern int DwcData_GetMessageType(void *message);
extern void DwcData_HandleMessageHeader(int playerId, void *data, int size);
extern void Dwc_SetError(int kind, int detail);

/* A reliably sent piece arrived: a header or a part of a body, by the player's receive state. */
void DwcData_ReceiveReliableData(void *connection, void *data, int size) {
    int playerId = Dwc_GetConnectionPlayerId(connection);

    switch (DwcData_GetReceiveState(playerId)) {
    case DWC_DATA_NO_BUFFER: {
        unsigned int type = DwcData_GetMessageType(data);

        if (type < DWC_CONTROL_SYNC || type > DWC_CONTROL_SYNC_END) {
            return;
        }
        DwcData_HandleMessageHeader(playerId, data, size);
        return;
    }
    case DWC_DATA_WAIT_HEADER:
        DwcData_HandleMessageHeader(playerId, data, size);
        return;
    case DWC_DATA_BODY:
        DwcData_ProcessReceivedChunk(playerId, data, size);
        return;
    case DWC_DATA_CONTROL:
        DwcData_ReceiveControlData(playerId, data, size);
        return;
    case DWC_DATA_DISCARD:
        gDwcDataWork->players[playerId].receiveState = DWC_DATA_WAIT_HEADER;
        gDwcDataWork->players[playerId].receivedLength = 0;
        gDwcDataWork->players[playerId].messageLength = 0;
        return;
    default:
        Dwc_SetError(6, -97610);
        return;
    }
}
