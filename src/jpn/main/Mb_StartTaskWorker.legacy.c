#include "../game/download_play.h"
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

/* Use the space following the worker as its stack, rounded down to whole words. */
void Mb_StartTaskWorker(MbWorker *memory, int size) {
    int irq;
    int stackSize;

    irq = OS_DisableIrq();
    if (gMbTaskWorker == 0) {
        gMbTaskWorker = memory;
        Mb_ResetTask(&memory->lastTask);
        memory->head = 0;
        stackSize = (size - (int)sizeof(MbWorker)) & ~3;
        OS_CreateThread((struct OSThread *)memory->thread, Mb_RunTaskWorker, memory,
            (char *)(memory + 1) + stackSize, stackSize, 0);
        OS_WakeupThreadDirect(memory->thread);
    }
    OS_RestoreIrq(irq);
}
