#include <nitro/os_irq.h>
#include "../game/file_system.h"

extern int gFsDefaultDmaNo;
extern FSArchive gFsRomArchive;
extern int FS_SuspendArchive(FSArchive *archive);
extern int FS_ResumeArchive(FSArchive *archive);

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
