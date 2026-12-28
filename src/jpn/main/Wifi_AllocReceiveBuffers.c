#include <nitro/mi.h>

#include "../game/wifi_session.h"

/* Makes a receive buffer for each player but this one. Returns -1 when memory is short, else 0. */
int Wifi_AllocReceiveBuffers(WifiSession *session, int maxPlayers, int playerBufferSize) {
    int size = (maxPlayers - 1) * playerBufferSize;
    void *buffers;

    session->maxPlayers = maxPlayers;
    session->playerBufferSize = playerBufferSize;
    buffers = Wifi_AllocateClearedBlock(session, size, 4);
    if (buffers == 0) {
        return -1;
    }
    MI_CpuFill8(buffers, 0, size);
    session->playerBuffers = buffers;
    return 0;
}
