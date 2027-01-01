#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

#include "game/file_system.h"

/* Waits until the file's command is done. If no thread waits for it yet, this one waits for the
 * command's turn and runs it here. Returns 1 if the command succeeded. */
int FS_WaitAsync(FsFile *file) {
    int irq;
    int acquired = 0;
    irq = OS_DisableIrq();
    if ((file->flags & FS_FILE_BUSY) ? 1 : 0) {
        acquired = (file->flags & (FS_FILE_TURN | FS_FILE_SYNC)) ? 0 : 1;
        if (acquired) {
            file->flags |= FS_FILE_SYNC;
            do {
                OS_SleepThread(&file->queue);
            } while (!(file->flags & FS_FILE_TURN));
        } else {
            do {
                OS_SleepThread(&file->queue);
            } while ((file->flags & FS_FILE_BUSY) ? 1 : 0);
        }
    }
    OS_RestoreIrq(irq);
    if (acquired) {
        return FSi_ExecuteSyncCommand(file);
    }
    return file->result == FS_RESULT_OK ? 1 : 0;
}
