/* Request increasing socket buffer sizes, then query the resulting sizes. */

#include "../game/buddy_profiles.h"
#include "../game/gs_sockets.h"

void Gpi_RequestLargerSocketBuffers(int socket) {
    Gs_SetReceiveBufferSize(socket, 0x4000);
    Gs_SetReceiveBufferSize(socket, 0x8000);
    Gs_SetReceiveBufferSize(socket, 0x10000);
    Gs_SetReceiveBufferSize(socket, 0x20000);
    Gs_SetReceiveBufferSize(socket, 0x40000);
    Gs_SetSendBufferSize(socket, 0x4000);
    Gs_SetSendBufferSize(socket, 0x8000);
    Gs_SetSendBufferSize(socket, 0x10000);
    Gs_GetReceiveBufferSize(socket);
    Gs_GetSendBufferSize(socket);
}
