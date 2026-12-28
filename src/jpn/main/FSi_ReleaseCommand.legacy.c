#include <nitro/fs_inner.h>
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>
#include "../game/file_system.h"

/* Takes a file out of its archive's queue, stores the result and wakes who waits for it. */
void FSi_ReleaseCommand(void *file, int result) {
    int irq = OS_DisableIrq();
    FsFile *self = file;
    FsFile *prev = self->prev;
    FsFile *next = self->next;

    if (prev != 0) {
        prev->next = next;
    }
    if (next != 0) {
        next->prev = prev;
    }
    self->prev = 0;
    self->next = self->prev;
    self->flags &=
        ~(FS_FILE_BUSY | FS_FILE_CANCEL | FS_FILE_SYNC | FS_FILE_RUNNING | FS_FILE_TURN);
    self->result = result;
    OS_WakeupThread(&self->queue);
    OS_RestoreIrq(irq);
}
