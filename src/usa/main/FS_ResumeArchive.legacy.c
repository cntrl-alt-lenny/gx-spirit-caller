#include <nitro/os_irq.h>
#include "../game/file_system.h"

int FS_ResumeArchive(FSArchive *archive) {
    FsFile *file = 0;
    int irq = OS_DisableIrq();
    int locked = (archive->flags & FS_ARCHIVE_SUSPENDED) ? 1 : 0;
    int unlocked = (locked == 0) ? 1 : 0;
    if (!unlocked) {
        archive->flags &= ~FS_ARCHIVE_SUSPENDED;
        file = FSi_NextCommand(archive);
    }
    OS_RestoreIrq(irq);
    if (file != 0) {
        FSi_ExecuteAsyncCommand(file);
    }
    return unlocked;
}
