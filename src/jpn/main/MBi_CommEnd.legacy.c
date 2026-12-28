/* MBi_CommEnd: begins to end the connection. If there is a loading thread, it does that as its last
 * task. Does nothing and returns 1 if the end has begun already. */
#include "../game/download_play.h"
#include <nitro/os_irq.h>

int MBi_CommEnd(void) {
    int result = 1;
    int irq = OS_DisableIrq();

    if (gMbCommWork->isEnding == 0) {
        gMbCommWork->isScanning = 0;
        gMbCommWork->isEnding = 1;
        if (Mb_HasTaskWorker() != 0) {
            Mb_QueueShutdownTask(MBi_OnReset);
            result = 0;
        } else {
            result = MBi_CallReset();
        }
    }
    OS_RestoreIrq(irq);
    return result;
}
