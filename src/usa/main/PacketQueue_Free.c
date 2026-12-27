#include <nitro/os_irq.h>

#include "../game/packet_queue.h"

void PacketQueue_Free(PacketQueue *queue) {
    int irq = OS_DisableIrq();
    if (queue != 0) {
        void *buffer = queue->buffer;
        Release release = queue->release;
        if (buffer != 0) {
            release(buffer);
        }
        release(queue);
    }
    {
        int inner = OS_DisableIrq();
        data_0219b1d4 = 0;
        OS_RestoreIrq(inner);
    }
    OS_RestoreIrq(irq);
}
