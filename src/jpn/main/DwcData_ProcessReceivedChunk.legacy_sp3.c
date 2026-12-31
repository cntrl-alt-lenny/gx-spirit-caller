#include "../game/dwc_status.h"
#include <nitro/os_time.h>

#include "../game/dwc_match.h"

extern void MI_CpuCopyBytes(const void *source, void *destination, int size); /* copies bytes */

/* Takes the next piece of a message body; a complete message goes to the game. */
void DwcData_ProcessReceivedChunk(int playerId, void *data, int size) {
    DwcDataPlayer *player = &gDwcDataWork->players[playerId];
    void (*callback)(int, void *, int);
    int total;

    if (DwcData_GetReceiveState(playerId) == DWC_DATA_BODY) {
        if (player->receivedLength + size > player->receiveBufferSize) {
            Dwc_SetError(6, -97620);
            return;
        }
        MI_CpuCopyBytes(data, player->receiveBuffer + player->receivedLength, size);
    }
    player->receivedLength += size;
    total = player->messageLength;
    if (player->receivedLength == total) {
        player->receiveState = DWC_DATA_WAIT_HEADER;
        player->receivedLength = 0;
        player->messageLength = 0;
        callback = gDwcDataWork->receiveCallback;
        if (callback != 0) {
            callback(playerId, player->receiveBuffer, total);
        }
    }
    if (gDwcDataWork->timeoutCallback == 0) {
        return;
    }
    if (player->timeout == 0) {
        return;
    }
    player->receiveTick = OS_GetTick();
}
