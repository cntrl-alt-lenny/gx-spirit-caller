/* Gs_IsSocketWritable: out-param query — Gs_PollSocket(a0,0,&out,0); return out on
 * success (==1) else 0. legacy_sp3 tier (1.2/sp4). */
#include "../game/gs_sockets.h"

int Gs_IsSocketWritable(int sock) {
    int writable = 0;
    if (Gs_PollSocket(sock, 0, &writable, 0) == 1) {
        return writable;
    }
    return 0;
}
