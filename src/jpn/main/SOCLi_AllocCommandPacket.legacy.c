#include <nitro/os_sync.h>

typedef struct CommandPacket CommandPacket;

extern char gSoclCommandPacketQueue[];

/* Takes a packet from the queue of free ones; null when there is none and `wait` is 0. */
CommandPacket *SOCLi_AllocCommandPacket(int wait) {
    CommandPacket *packet;

    if (OS_ReceiveMessage(gSoclCommandPacketQueue, &packet, wait)) {
        return packet;
    }
    return 0;
}
