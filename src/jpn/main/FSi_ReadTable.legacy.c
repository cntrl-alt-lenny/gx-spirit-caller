#include <nitro/os_irq.h>
#include <nitro/os_sync.h>
#include "../game/file_system.h"

/* Reads from a table of an archive and moves the cursor past what was asked for. Returns once the
 * read has ended, with its result: the data is there only if that is FS_RESULT_OK. */
int FSi_ReadTable(FsTableCursor *cursor, void *dst, int size) {
    FSArchive *archive = cursor->archive;
    int result;

    archive->flags |= FS_ARCHIVE_SYNC_WAIT;

    {
        FsArchiveRead *read = archive->callbackC;
        result = read(archive, dst, cursor->offset, size);
    }

    switch (result) {
    case FS_RESULT_OK:
    case FS_RESULT_FAILED:
        archive->flags &= ~FS_ARCHIVE_SYNC_WAIT;
        break;

    case FS_RESULT_ASYNC: {
        int irq = OS_DisableIrq();

        while ((archive->flags & FS_ARCHIVE_SYNC_WAIT) != 0) {
            OS_SleepThread(&archive->syncQueue);
        }

        OS_RestoreIrq(irq);
        result = ((FsFile *)archive->pendingList)->result;
        break;
    }
    }

    cursor->offset += size;

    return result;
}
