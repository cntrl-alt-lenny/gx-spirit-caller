/* When the tail runs out of space, mark the gap and try the start of the buffer. */
#include <nitro/os_irq.h>

/* Copy the payload after the header. */
extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);

#include "../game/packet_queue.h"

typedef struct {
    unsigned char type, wrap;
    unsigned short length;
} PacketHeader;

int PacketQueue_Add(PacketQueue *queue, int type, const void *src, unsigned int length) {
    int irq, result;
    unsigned int tail, end, slot;

    if (queue == 0) {
        return -1;
    }
    if (src == 0) {
        return 0;
    }
    slot = ((length + 3) & ~3u) + 4;
    if (queue->size <= slot * 2) {
        return -1;
    }
    irq = OS_DisableIrq();
    tail = queue->tail;
    result = 0;
    if (tail + slot > queue->size) {
        if (tail + 4 <= queue->size) {
            PacketHeader *header = (PacketHeader *)(queue->buffer + tail);

            header->type = 0;
            header->wrap = 1;
            header->length = 0;
        }
        tail = 0;
        if (slot > queue->head) {
            result = -1;
            goto restoreInterrupts;
        }
    }
    end = tail + slot;
    if (tail < queue->head && end > queue->head) {
        result = -1;
    } else {
        PacketHeader *header = (PacketHeader *)(queue->buffer + tail);

        header->type = type;
        header->wrap = 0;
        header->length = length;
        MI_CpuCopyBytes(src, header + 1, length);
        queue->tail = end;
        if (end == queue->size) {
            queue->tail = 0;
        } else if (end == queue->size) {
            result = -1;
        }
    }
restoreInterrupts:
    OS_RestoreIrq(irq);
    return result;
}
