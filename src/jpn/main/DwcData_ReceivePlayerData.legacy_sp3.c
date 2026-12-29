#include <nitro/os_time.h>

#include "../game/dwc_match.h"

extern unsigned char Dwc_GetConnectionPlayerId(void *connection);
extern void MI_CpuCopyBytes(const void *source, void *destination, int size); /* copies bytes */

/* A message sent unreliably: it arrives whole and has no header. */
void DwcData_ReceivePlayerData(void *connection, void *data, int size) {
    int playerId = Dwc_GetConnectionPlayerId(connection);
    DwcDataPlayer *player = &gDwcDataWork->players[playerId];
    void (*callback)(int, void *, int);

    if (player->receiveBuffer == 0) {
        return;
    }
    if (player->receiveBufferSize < size) {
        return;
    }
    MI_CpuCopyBytes(data, player->receiveBuffer, size);

    callback = gDwcDataWork->receiveCallback;
    if (callback != 0) {
        callback(playerId, player->receiveBuffer, size);
    }

    if (gDwcDataWork->timeoutCallback == 0) {
        return;
    }
    if (player->timeout == 0) {
        return;
    }
    player->receiveTick = OS_GetTick();
}
