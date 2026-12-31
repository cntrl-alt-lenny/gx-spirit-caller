#include "../game/socket_service.h"
#include "../game/sockets.h"

/* Frees the command packets. Returns -1 while some of them are still in use. */
int SOCLi_CleanupCommandPacketQueue(void) {
    if (gSoclCommandPacketQueue.used < gSoclCommandPacketQueue.capacity) {
        return -1;
    }
    gSoclConfig->free(gSoclCommandPacketBuffer);
    gSoclCommandPacketBuffer = 0;
    return 0;
}
