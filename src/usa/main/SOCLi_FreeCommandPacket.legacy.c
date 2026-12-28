/* SOCLi_FreeCommandPacket: if a0, OS_SendMessage(&tbl, a0, 0). Legacy 1.2/sp2p3. */
#include <nitro/os_sync.h>

#include "../game/sockets.h"

void SOCLi_FreeCommandPacket(CommandPacket *packet) {
    if (packet == 0) {
        return;
    }
    OS_SendMessage(&gSoclCommandPacketQueue, packet, 0);
}
