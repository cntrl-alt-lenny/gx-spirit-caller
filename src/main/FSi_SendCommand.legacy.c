#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

#include <nitro/fs_inner.h>
#include "game/file_system.h"

/* The commands from FS_COMMAND_SEEK_DIR to FS_COMMAND_CLOSE: the caller always waits for them. */
#define COMMANDS_TO_WAIT_FOR 0x1fc

/* Puts a command at the end of its archive's queue. If nothing runs there, it starts the archive and
 * runs the command at once; else a caller that waits sleeps until its turn comes, and one that does
 * not wait goes on. Returns 0 if the archive is being unloaded or a command that was waited for
 * failed, else 1. */
int FSi_SendCommand(FsFile *file, int command) {
    FSArchive *archive = file->archive;
    int mask = 1 << command;
    int irq;
    FsQueueLink *head, *cur, *next;
    int active;

    file->command = command;
    file->result = FS_RESULT_WAITING;
    file->flags |= FS_FILE_BUSY;
    irq = OS_DisableIrq();
    if (archive->flags & FS_ARCHIVE_UNLOADING) {
        FSi_ReleaseCommand(file, FS_RESULT_CANCELLED);
        OS_RestoreIrq(irq);
        return 0;
    }
    head = &archive->queueHead;
    if (mask & COMMANDS_TO_WAIT_FOR) {
        file->flags |= FS_FILE_SYNC;
    }
    cur = file->link.prev;
    next = file->link.next;
    if (cur) {
        cur->next = next;
    }
    if (next) {
        next->prev = cur;
    }
    cur = head;
    next = cur->next;
    while (next) {
        cur = next;
        next = next->next;
    }
    cur->next = &file->link;
    file->link.prev = cur;
    file->link.next = 0;
    active = 0;
    if (archive->flags & FS_ARCHIVE_SUSPENDED) {
        active = 1;
    }
    if (!active && !(archive->flags & FS_ARCHIVE_RUNNING)) {
        archive->flags |= FS_ARCHIVE_RUNNING;
        OS_RestoreIrq(irq);
        if (archive->modeBits & (1 << FS_COMMAND_BEGIN)) {
            FsArchiveProc *proc = archive->procHandler;
            proc(file, FS_COMMAND_BEGIN);
        }
        irq = OS_DisableIrq();
        file->flags |= FS_FILE_TURN;
        active = (file->flags & FS_FILE_SYNC) ? 1 : 0;
        if (!active) {
            OS_RestoreIrq(irq);
            FSi_ExecuteAsyncCommand(file);
            return 1;
        }
        OS_RestoreIrq(irq);
    } else {
        active = (file->flags & FS_FILE_SYNC) ? 1 : 0;
        if (!active) {
            OS_RestoreIrq(irq);
            return 1;
        }
        do {
            OS_SleepThread(&file->queue);
        } while (!(file->flags & FS_FILE_TURN));
        OS_RestoreIrq(irq);
    }
    return FSi_ExecuteSyncCommand(file);
}
