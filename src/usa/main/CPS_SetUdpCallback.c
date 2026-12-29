#include "../game/thread_state.h"
#include "../game/sockets.h"

void CPS_SetUdpCallback(int callback) {
    CpsSocket *socket = gOsThreadInfo.current->socket;

    if (socket != 0) {
        socket->udpCallback = (int (*)(void *, unsigned int, void *))callback;
    }
}
