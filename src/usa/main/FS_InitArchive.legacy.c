/* FS_InitArchive: clears the archive and empties its two thread queues. */
#include "../game/file_system.h"
#include <nitro/mi.h>
#include <nitro/fs_archive.h>

void FS_InitArchive(FSArchive *archive) {
    volatile FSArchive *queues = archive; /* volatile: each tail is read back for the head */

    MI_CpuFill8(archive, 0, sizeof(*archive));
    queues->syncQueue.tail = 0;
    queues->syncQueue.head = queues->syncQueue.tail;
    queues->waitQueue.tail = 0;
    queues->waitQueue.head = queues->waitQueue.tail;
}
