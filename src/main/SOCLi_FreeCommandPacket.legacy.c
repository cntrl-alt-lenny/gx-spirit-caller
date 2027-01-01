/* Gives a command packet back to the free ones. */
#include <nitro/os_sync.h>

#include "game/sockets.h"

void SOCLi_FreeCommandPacket(CommandPacket *packet) {
    if (packet == 0) {
        return;
    }
    OS_SendMessage(&gSoclCommandPacketQueue, packet, 0);
}
