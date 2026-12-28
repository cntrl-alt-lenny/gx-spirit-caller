/* Waits for a datagram, or on a ping socket for an echo reply. Stores in *length how much of it is
 * in the receive buffer, and returns that buffer. */
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

#include "../game/cps.h"

u8 *udp_read_raw(int *length, CpsSocket *socket) {
    int waiting;
    int irq;

    irq = OS_DisableIrq();
    waiting = socket->receiveLength;
    while (waiting == 0) {
        socket->wait = CPS_WAIT_DATAGRAM;
        OS_SleepThread(NULL);
        waiting = socket->receiveLength;
    }
    OS_RestoreIrq(irq);
    *length = waiting;
    return socket->receiveBuffer;
}
