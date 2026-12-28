#include <nitro/fs_inner.h>
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>
#include "../game/file_system.h"

static inline int is_sync(FsFile *file) {
    if (file->flags & FS_FILE_SYNC) {
        return 1;
    } else {
        return 0;
    }
}

void FSi_ExecuteAsyncCommand(FsFile *self) {
    FSArchive *archive = self->archive;
    int irq;

    if (!self) {
        return;
    }
    do {
        irq = OS_DisableIrq();
        self->flags |= FS_FILE_TURN;
        if (is_sync(self) != 0U) {
            OS_WakeupThread(&self->queue);
            OS_RestoreIrq(irq);
            return;
        }
        self->flags |= FS_FILE_RUNNING;
        OS_RestoreIrq(irq);
        if (FSi_TranslateCommand(self, self->command) == FS_RESULT_ASYNC) {
            return;
        }
        self = FSi_NextCommand(archive);
    } while (self);
}
