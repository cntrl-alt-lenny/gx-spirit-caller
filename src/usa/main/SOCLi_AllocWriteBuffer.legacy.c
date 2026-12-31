#include "../game/sockets.h"
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

/* Finds room in the ring: *offset is where it starts. Returns up to `requested` bytes, or 0 when
 * there are fewer than `minimum` (or `requested`, if smaller); bit 0 of wait waits for them. */
int SOCLi_AllocWriteBuffer(Socket *socket, int requested, int minimum, int *offset, int wait) {
    int needed = minimum;
    SendPipe *sendPipe;
    int result;
    int irq;
    int keepWaiting;

    sendPipe = socket->sendPipe;
    if (needed > requested) {
        needed = requested;
    }
    irq = OS_DisableIrq();
    keepWaiting = wait & 1;
    for (;;) {
        result = SOCLi_GetWriteBufferFreeSize(socket);
        if (result >= needed) {
            *offset = sendPipe->writeOffset;
            if (result >= requested) {
                result = requested;
            }
            break;
        }
        if (!keepWaiting) {
            result = 0;
            break;
        }
        OS_SleepThread(&sendPipe->writers);
    }
    OS_RestoreIrq(irq);
    return result;
}
