/* 1 if the socket can take data. */
#include "game/gs_sockets.h"

int Gs_IsSocketWritable(int sock) {
    int writable = 0;
    if (Gs_PollSocket(sock, 0, &writable, 0) == 1) {
        return writable;
    }
    return 0;
}
