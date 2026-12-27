/* The slot includes a four-byte header and the payload rounded up to a word. */
#include <nitro/os_irq.h>

#include "../game/packet_queue.h"

void PacketQueue_Drop(PacketQueue *queue) {
    int irq;
    unsigned int nextHead;
    unsigned short length;

    if (queue == 0) {
        return;
    }
    irq = OS_DisableIrq();
    if (queue->head != queue->tail) {
        unsigned int slotSize;

        length = *(unsigned short *)(queue->buffer + queue->head + 2);
        slotSize = ((length + 3) & ~3u) + 4;
        nextHead = queue->head + slotSize;
        if (nextHead == queue->size) {
            nextHead = 0;
        } else if (nextHead > queue->size) {
            nextHead = 0;
        }
        queue->head = nextHead;
    }
    OS_RestoreIrq(irq);
}
