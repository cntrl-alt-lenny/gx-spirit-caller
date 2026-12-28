/* Waits for data while the connection is established and nothing is buffered. Stores the number of
 * bytes waiting in *length and returns where they are, or NULL when there are none. */
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

#include "../game/cps.h"

u8 *CPSi_TcpReadRaw(int *length, CpsSocket *socket) {
    if (socket->receiveLength == 0 && socket->state == CPS_STATE_ESTABLISHED) {
        int irq = OS_DisableIrq();

        while (socket->receiveLength == 0 && socket->state == CPS_STATE_ESTABLISHED) {
            socket->wait = CPS_WAIT_STREAM;
            OS_SleepThread(NULL);
        }
        OS_RestoreIrq(irq);
    } else {
        OS_YieldThread();
    }
    *length = socket->receiveLength;
    if (*length != 0) {
        return socket->receiveBuffer;
    }
    return NULL;
}
