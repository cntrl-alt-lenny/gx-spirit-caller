#include <nitro/fs_inner.h>
#include <nitro/os_irq.h>
#include "../game/file_system.h"

extern int FS_SuspendArchive(FSArchive *archive);
extern int FS_ResumeArchive(FSArchive *archive);

static inline int acquire(FSArchive *archive, unsigned int flags) {
    return FS_SuspendArchive(archive);
}

int FS_UnloadArchive(FSArchive *archive) {
    int irq = OS_DisableIrq();
    int active = (archive->flags & FS_ARCHIVE_LOADED) ? 1 : 0;

    if (active != 0) {
        int acquired = acquire(archive, archive->flags);
        FsFile *file;

        archive->flags |= 0x80;
        file = archive->pendingList;
        while (file != 0) {
            FsFile *next = file->next;

            FSi_ReleaseCommand(file, FS_RESULT_CANCELLED);
            file = next;
        }
        archive->pendingList = 0;
        if (acquired != 0) {
            FS_ResumeArchive(archive);
        }
        archive->mapBase = 0;
        archive->region1Ptr = 0;
        archive->region1Size = 0;
        archive->region2Ptr = 0;
        archive->region2Size = 0;
        *(volatile u32 *)&archive->nameOffset = 0;
        archive->fatOffset = *(volatile u32 *)&archive->nameOffset;
        archive->flags &= ~0xa2;
    }
    OS_RestoreIrq(irq);
    return 1;
}
