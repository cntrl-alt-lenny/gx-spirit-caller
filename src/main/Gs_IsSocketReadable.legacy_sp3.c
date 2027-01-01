/* 1 if the socket has data to read. */
#include "game/gs_sockets.h"
#include "game/server_browser.h"

int Gs_IsSocketReadable(int sock) {
    int readable = 0;
    if (Gs_PollSocket(sock, &readable, 0, 0) == 1) {
        return readable;
    }
    return 0;
}
