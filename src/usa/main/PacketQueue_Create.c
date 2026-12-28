/* Allocate the queue if the caller did not supply one. Its buffer is aligned to 32 bytes. */
#include <nitro/mi.h>
#include <nitro/os_irq.h>

#include "../game/packet_queue.h"

void PacketQueue_Create(PacketQueue *queue, Allocate allocate, Release release, int size) {
    int irq;
    void *buffer;

    if (queue == 0) {
        queue = allocate(0x18, 4);
        if (queue == 0) {
            return;
        }
        MI_CpuFill8(queue, 0, 0x18);
    }
    irq = OS_DisableIrq();
    gCurrentPacketQueue = queue;
    OS_RestoreIrq(irq);
    PacketQueue_SetAllocator(queue, allocate, release);
    queue->size = size;
    buffer = queue->allocate(size, 0x20);
    queue->buffer = buffer;
    MI_CpuFill8(buffer, 0, queue->size);
}
