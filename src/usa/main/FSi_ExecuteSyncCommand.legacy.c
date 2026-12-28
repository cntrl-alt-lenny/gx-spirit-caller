#include <nitro/fs_inner.h>
#include "../game/file_system.h"

/* Runs a command in the caller's thread, then lets the archive's next one start. Returns 1 on
 * success. */
int FSi_ExecuteSyncCommand(FsFile *file) {
    int result;
    FsFile *next;

    result = FSi_TranslateCommand(file, file->command);
    FSi_ReleaseCommand(file, result);
    next = FSi_NextCommand(file->archive);
    if (next != 0) {
        FSi_ExecuteAsyncCommand(next);
    }
    return file->result == FS_RESULT_OK;
}
