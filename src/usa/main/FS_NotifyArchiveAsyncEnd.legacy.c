#include <nitro/fs_inner.h>
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>
#include "../game/file_system.h"

/* A read that returned FS_RESULT_ASYNC has ended. For an asynchronous command this ends the command
 * and starts the next one, for a synchronous one it wakes the thread that waits. */
void FS_NotifyArchiveAsyncEnd(FSArchive *archive, int result) {
    if ((archive->flags & FS_ARCHIVE_ASYNC_WAIT) != 0) {
        FsFile *file = archive->pendingList;

        archive->flags &= ~FS_ARCHIVE_ASYNC_WAIT;
        FSi_ReleaseCommand(file, result);
        {
            FsFile *next = FSi_NextCommand(archive);

            if (next == 0) {
                return;
            }
            FSi_ExecuteAsyncCommand(next);
        }
    } else {
        FsFile *file = archive->pendingList;
        int irq = OS_DisableIrq();

        file->result = result;
        archive->flags &= ~FS_ARCHIVE_SYNC_WAIT;
        OS_WakeupThread(&archive->syncQueue);
        OS_RestoreIrq(irq);
    }
}
