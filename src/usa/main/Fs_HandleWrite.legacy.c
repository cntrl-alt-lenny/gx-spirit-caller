#include "../game/file_system.h"

int Fs_HandleWrite(void *file) {
    FsFile *self = file;
    int position = self->open.file.position;
    int size = self->arg.io.size;
    FSArchive *archive = self->archive;
    void *buffer = self->arg.io.buffer;

    self->open.file.position = position + size;
    return ((FsArchiveWrite *)archive->callbackB)(archive, buffer, position, size);
}
