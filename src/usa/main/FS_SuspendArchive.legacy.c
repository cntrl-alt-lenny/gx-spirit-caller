#include <nitro/os_irq.h>
#include <nitro/os_sync.h>
#include "../game/file_system.h"

int FS_SuspendArchive(FSArchive *archive) {
    int irq = OS_DisableIrq();
    int locked = (archive->flags & FS_ARCHIVE_SUSPENDED) ? 1 : 0;
    int acquired = (locked == 0) ? 1 : 0;
    if (acquired) {
        if (archive->flags & FS_ARCHIVE_RUNNING) {
            archive->flags |= FS_ARCHIVE_SUSPEND_REQUESTED;
            do {
                OS_SleepThread(&archive->waitQueue);
            } while (archive->flags & FS_ARCHIVE_SUSPEND_REQUESTED);
        } else {
            archive->flags |= FS_ARCHIVE_SUSPENDED;
        }
    }
    OS_RestoreIrq(irq);
    return acquired;
}
