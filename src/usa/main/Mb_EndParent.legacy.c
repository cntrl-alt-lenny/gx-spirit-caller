#include <nitro/os_irq.h>

#include "../game/download_play.h"

/* Starts the shutdown of download play. Only allowed when the caller started the wireless library:
 * stops the program otherwise. */
void Mb_EndParent(void) {
    int irq = OS_DisableIrq();

    if (gMbWork->isLibraryKept == 0) {
        OS_HaltForever();
    }
    MBi_CommEnd();
    OS_RestoreIrq(irq);
}
