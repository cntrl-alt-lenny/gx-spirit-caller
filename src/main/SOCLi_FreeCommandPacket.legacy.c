/* SOCLi_FreeCommandPacket: if a0, OS_SendMessage(&tbl, a0, 0). Legacy 1.2/sp2p3. */
#include <nitro/os_sync.h>

extern char gSoclCommandPacketQueue[];

void SOCLi_FreeCommandPacket(void *packet) {
    if (packet == 0) {
        return;
    }
    OS_SendMessage(gSoclCommandPacketQueue, packet, 0);
}
