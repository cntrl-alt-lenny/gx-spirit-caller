/* A wrap header redirects the reader to the first slot. Leave the packet for PacketQueue_Drop. */
#include <nitro/os_irq.h>

#include "../game/packet_queue.h"

typedef struct {
    unsigned char type, wrap;
    unsigned short length;
} PacketHeader;

void *PacketQueue_Peek(PacketQueue *queue, unsigned int *length) {
    int irq;
    void *result;
    PacketHeader *header;
    unsigned int head;

    if (queue == 0) {
        return 0;
    }
    irq = OS_DisableIrq();
    if (queue->head == queue->tail) {
        result = 0;
    } else {
        for (;;) {
            header = (PacketHeader *)(queue->buffer + queue->head);
            if (header->wrap == 1) {
                result = 0;
                head = 0;
                queue->head = head;
                if (queue->tail == 0) {
                    break;
                }
                header = (PacketHeader *)(queue->buffer + (unsigned int)result);
            }
            *length = header->length;
            result = header + 1;
            break;
        }
    }
    OS_RestoreIrq(irq);
    return result;
}
