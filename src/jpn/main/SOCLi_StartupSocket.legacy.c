#include "../game/sockets.h"
#include <nitro/mi.h>
#include <nitro/os_irq.h>

/* Allocates a socket and adds it to the sockets in use. Returns NULL without memory. */
Socket *SOCLi_StartupSocket(SocketSettings *settings) {
    int size = SOCLi_GetSizeSocket(settings);
    Socket *socket;
    int irq = OS_DisableIrq();

    socket = gSoclConfig->alloc(size);
    if (socket != 0) {
        MI_CpuFill8(socket, 0, size);
        SOCLi_InitSocket(socket, settings);
        SOCLi_AddOpenSocket(socket);
    }
    OS_RestoreIrq(irq);
    return socket;
}
