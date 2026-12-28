/* Mb_QueueShutdownTask: queues MbWorker.lastTask, which ends the loading thread; `done` is called
 * just before. */
#include "../game/download_play.h"
#include <nitro/os_irq.h>

extern MbWorker *gMbTaskWorker;

void Mb_QueueShutdownTask(void (*done)(MbTask *task)) {
    int saved = OS_DisableIrq();
    if (Mb_HasTaskWorker()) {
        Mb_QueueTask(&gMbTaskWorker->lastTask, 0, done, 0);
    }
    OS_RestoreIrq(saved);
}
