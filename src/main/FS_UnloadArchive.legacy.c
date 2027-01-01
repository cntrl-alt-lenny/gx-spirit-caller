#include <nitro/fs_inner.h>
#include <nitro/os_irq.h>
#include "game/file_system.h"

/* The unused argument is there only to match. */
static inline int suspendArchive(FSArchive *archive, unsigned int flags) {
    return FS_SuspendArchive(archive);
}

/* Cancels the waiting commands and forgets the archive's tables. The name stays registered. */
int FS_UnloadArchive(FSArchive *archive) {
    int irq = OS_DisableIrq();
    int active = (archive->flags & FS_ARCHIVE_LOADED) ? 1 : 0;

    if (active != 0) {
        int wasRunning = suspendArchive(archive, archive->flags);
        FsFile *file;

        archive->flags |= FS_ARCHIVE_UNLOADING;
        file = archive->pendingList;
        while (file != 0) {
            FsFile *next = file->next;

            FSi_ReleaseCommand(file, FS_RESULT_CANCELLED);
            file = next;
        }
        archive->pendingList = 0;
        if (wasRunning != 0) {
            FS_ResumeArchive(archive);
        }
        archive->mapBase = 0;
        archive->region1Ptr = 0;
        archive->region1Size = 0;
        archive->region2Ptr = 0;
        archive->region2Size = 0;
        /* both become 0; the way round only matches the original */
        *(volatile u32 *)&archive->nameOffset = 0;
        archive->fatOffset = *(volatile u32 *)&archive->nameOffset;
        archive->flags &= ~(FS_ARCHIVE_LOADED | FS_ARCHIVE_CANCEL | FS_ARCHIVE_UNLOADING);
    }
    OS_RestoreIrq(irq);
    return 1;
}
