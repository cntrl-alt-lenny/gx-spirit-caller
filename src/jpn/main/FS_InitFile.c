#include <nitro/fs.h>
#include "../game/file_system.h"

void FS_InitFile(void *file) {
    volatile FsFile *self = file; /* the original reads each NULL back from the file */

    self->prev = 0;
    self->next = self->prev;
    self->queue.tail = 0;
    self->queue.head = self->queue.tail;
    self->archive = 0;
    self->command = FS_COMMAND_NONE;
    self->flags = 0;
}
