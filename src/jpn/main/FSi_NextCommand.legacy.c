#include <nitro/fs.h>
#include <nitro/fs_inner.h>
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>
#include "../game/file_system.h"

/* Takes the cancelled files out of the queue and returns the one to run now, or NULL: also when the
 * next command is a synchronous one, whose own thread is woken to run it. */
FsFile *FSi_NextCommand(FSArchive *archive) {
    FsFile event;
    FsFile *file, *next;
    int irq, started;

    irq = OS_DisableIrq();
    if (archive->flags & FS_ARCHIVE_CANCEL) {
        archive->flags &= ~FS_ARCHIVE_CANCEL;
        file = archive->pendingList;
        if (file) {
            do {
                next = file->next;
                if ((file->flags & FS_FILE_CANCEL) ? 1 : 0) {
                    if (archive->pendingList == file) {
                        archive->pendingList = next;
                    }
                    FSi_ReleaseCommand(file, FS_RESULT_CANCELLED);
                    if (next == 0) {
                        next = archive->pendingList;
                    }
                }
                file = next;
            } while (next != 0);
        }
    }
    if (!(archive->flags & FS_ARCHIVE_SUSPEND_REQUESTED)
        && !((archive->flags & FS_ARCHIVE_SUSPENDED) ? 1 : 0)
        && (file = archive->pendingList) != 0) {
        started = !((archive->flags & FS_ARCHIVE_RUNNING) ? 1 : 0);
        if (started) {
            archive->flags |= FS_ARCHIVE_RUNNING;
        }
        OS_RestoreIrq(irq);
        if (started && (archive->modeBits & (1 << FS_COMMAND_BEGIN))) {
            ((FsArchiveProc *)archive->procHandler)(file, FS_COMMAND_BEGIN);
        }
        irq = OS_DisableIrq();
        file->flags |= FS_FILE_TURN;
        if ((file->flags & FS_FILE_SYNC) ? 1 : 0) {
            OS_WakeupThread(&file->queue);
            OS_RestoreIrq(irq);
            return 0;
        }
        OS_RestoreIrq(irq);
        return file;
    }
    if (archive->flags & FS_ARCHIVE_RUNNING) {
        archive->flags &= ~FS_ARCHIVE_RUNNING;
        if (archive->modeBits & (1 << FS_COMMAND_END)) {
            FS_InitFile(&event);
            event.archive = archive;
            ((FsArchiveProc *)archive->procHandler)(&event, FS_COMMAND_END);
        }
    }
    if (archive->flags & FS_ARCHIVE_SUSPEND_REQUESTED) {
        archive->flags &= ~FS_ARCHIVE_SUSPEND_REQUESTED;
        archive->flags |= FS_ARCHIVE_SUSPENDED;
        OS_WakeupThread(&archive->waitQueue);
    }
    OS_RestoreIrq(irq);
    return 0;
}
