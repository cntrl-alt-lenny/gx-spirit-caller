#include <nitro/fs_inner.h>
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

#include "../game/file_system.h"

/* Despite its name, is_async returns true for synchronous requests that wait on syncQueue. */
static inline int is_async(FsFile *request) {
    if (request->flags & FS_FILE_SYNC) {
        return 1;
    } else {
        return 0;
    }
}

/* Try the archive handler first. Result 8 disables it for future calls of this command. */
int FSi_TranslateCommand(void *file, int command) {
    FsFile *request = file;
    int result;
    unsigned int bit = 1U << command;
    FSArchive *archive = request->archive;

    if (is_async(request) != 0U) {
        archive->flags |= FS_ARCHIVE_SYNC_WAIT;
    } else {
        archive->flags |= FS_ARCHIVE_ASYNC_WAIT;
    }
    if (archive->modeBits & bit) {
        result = ((FsArchiveProc *)archive->procHandler)(request, command);
        switch (result) {
        case FS_RESULT_OK:
        case FS_RESULT_FAILED:
        case 4:
            request->result = result;
            break;
        case 8:
            archive->modeBits &= ~bit;
            result = 7;
            break;
        }
    } else {
        result = 7;
    }
    if (result == 7) {
        result = gFsCommandHandlers[command](request);
    }
    if (result == FS_RESULT_ASYNC) {
        if (is_async(request) != 0U) {
            int saved = OS_DisableIrq();
            while (archive->flags & FS_ARCHIVE_SYNC_WAIT) {
                OS_SleepThread(&archive->syncQueue);
            }
            result = request->result;
            OS_RestoreIrq(saved);
        }
    } else {
        if (is_async(request) != 0U) {
            archive->flags &= ~FS_ARCHIVE_SYNC_WAIT;
            request->result = result;
        } else {
            archive->flags &= ~FS_ARCHIVE_ASYNC_WAIT;
            FSi_ReleaseCommand(request, result);
        }
    }
    return result;
}
