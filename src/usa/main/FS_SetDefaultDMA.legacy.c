#include "../game/file_archives.h"
#include <nitro/os_irq.h>
#include "../game/file_system.h"

int FS_SetDefaultDMA(int newval) {
    int saved = OS_DisableIrq();
    int old = gFsDefaultDmaNo;
    int result = FS_SuspendArchive(&gFsRomArchive);
    gFsDefaultDmaNo = newval;
    if (result != 0) {
        FS_ResumeArchive(&gFsRomArchive);
    }
    OS_RestoreIrq(saved);
    return old;
}
