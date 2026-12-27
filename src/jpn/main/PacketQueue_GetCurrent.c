/* Read the current queue while interrupts are masked. */
#include <nitro/os_irq.h>

#include "../game/packet_queue.h"

PacketQueue *PacketQueue_GetCurrent(void) {
    int irq = OS_DisableIrq();
    PacketQueue *queue = data_0219b1d4;
    OS_RestoreIrq(irq);
    return queue;
}
