#include "../game/file_system.h"

#include <nitro/fs_inner.h>

extern int FS_WaitAsync(FsFile *dev);

int FSi_ReadFileCore(FsFile *self, int buffer, int size, int async) {
    int old = (int)self->open.file.position;
    int requested = size;

    if (size > (int)self->open.file.bottom - old) {
        size = (int)self->open.file.bottom - old;
    }
    if (size < 0) {
        size = 0;
    }
    self->arg.io.buffer = (void *)buffer;
    self->arg.io.requested = requested;
    self->arg.io.size = size;
    if (async == 0) {
        self->flags |= 4;
    }
    FSi_SendCommand(self, 0);
    if (async == 0) {
        if (FS_WaitAsync(self) != 0) {
            size = (int)self->open.file.position - old;
        } else {
            size = -1;
        }
    }
    return size;
}
