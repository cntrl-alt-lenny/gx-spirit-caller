/* Gpi_EnlargeSocketBuffers: straight-line sequence of toggle calls on arg0.
 *   Gs_SetReceiveBufferSize(p, 0x4000); ...0x8000;0x10000;0x20000;0x40000
 *   Gs_SetSendBufferSize(p, 0x4000); ...0x8000;0x10000
 *   Gs_GetReceiveBufferSize(p); Gs_GetSendBufferSize(p)
 */

#include "../game/buddy_profiles.h"
#include "../game/gs_sockets.h"

void Gpi_EnlargeSocketBuffers(int p) {
    Gs_SetReceiveBufferSize(p, 0x4000);
    Gs_SetReceiveBufferSize(p, 0x8000);
    Gs_SetReceiveBufferSize(p, 0x10000);
    Gs_SetReceiveBufferSize(p, 0x20000);
    Gs_SetReceiveBufferSize(p, 0x40000);
    Gs_SetSendBufferSize(p, 0x4000);
    Gs_SetSendBufferSize(p, 0x8000);
    Gs_SetSendBufferSize(p, 0x10000);
    Gs_GetReceiveBufferSize(p);
    Gs_GetSendBufferSize(p);
}
