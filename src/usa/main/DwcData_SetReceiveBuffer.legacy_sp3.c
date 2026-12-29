#include "../game/dwc_data.h"
#include "../game/dwc_match.h"

int DwcData_SetReceiveBuffer(int playerId, unsigned char *buffer, int size) {
    DwcDataPlayer *p = DwcData_GetPlayerSlot(playerId);

    if (DwcData_GetReceiveState(playerId) == 2) {
        return 0;
    }
    p->receiveBuffer = buffer;
    p->receiveBufferSize = size;
    p->receiveState = 1;
    p->receivedLength = 0;
    p->messageLength = 0;
    return 1;
}
