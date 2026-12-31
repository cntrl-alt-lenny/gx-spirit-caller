#include <nitro/os_sync.h>

#include "../game/sockets.h"

/* Puts the packet into the pipe; a null packet ends the pipe's thread. Waits for room for a null
 * packet, or if bit 0 of `wait` is set (1 or 3). Returns 0, or -0x2a and frees the packet if the
 * pipe is full. */
int SOCLi_SendCommandPacket(void *pipe, CommandPacket *packet) {
    int flags;
    int sent;

    flags = (packet == 0) || ((packet->wait & 1) != 0);
    sent = OS_SendMessage(pipe, packet, flags);
    if (sent == 0) {
        SOCLi_FreeCommandPacket(packet);
    }
    return (sent != 0) ? 0 : -0x2a;
}
