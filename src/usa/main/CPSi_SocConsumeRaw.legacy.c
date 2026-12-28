#include <nitro/os_irq.h>
#include <runtime/string.h>
#include "../game/cps.h"

void CPSi_SocConsumeRaw(int size, CpsSocket *socket) {
    int saved = OS_DisableIrq();
    int cur = socket->receiveLength;
    int cond = 0;

    if (cur == socket->receiveCapacity) {
        if (size != 0) {
            cond = 1;
        }
    }
    if ((unsigned)size >= (unsigned)cur) {
        socket->receiveLength = 0;
    } else {
        int base = (int)socket->receiveBuffer;

        cur -= size;
        socket->receiveLength = cur;
        memmove((void *)base, (void *)(base + size), cur);
    }
    OS_RestoreIrq(saved);
    if (socket->state == 0xa) {
        return;
    }
    if (socket->state == 0xb) {
        return;
    }
    if (socket->receiveLength != 0 && cond == 0) {
        return;
    }
    tck_send_ack(socket, 0x1b);
}
