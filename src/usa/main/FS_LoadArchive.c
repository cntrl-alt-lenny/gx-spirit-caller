#include "../game/file_system.h"

/* Gives an archive its image, the places of its two tables and the functions that reach them.
 * Without functions the image is in memory. */
int FS_LoadArchive(FSArchive *archive, unsigned int image, unsigned int fatOffset,
    unsigned int fatSize, unsigned int nameOffset, unsigned int nameSize, void *readFunc,
    void *writeFunc) {
    volatile FSArchive *self = archive; /* the original reads three values back */
    void *read;
    void *write;

    self->mapBase = (void *)image;
    self->region1Size = fatSize;
    self->fatOffset = fatOffset;
    self->region1Ptr = (void *)self->fatOffset;
    self->region2Size = nameSize;
    self->nameOffset = nameOffset;
    self->region2Ptr = (void *)self->nameOffset;
    read = readFunc;
    if (read == 0) {
        read = FSi_ReadMemCallback;
    }
    self->callbackA = read;
    write = writeFunc;
    if (write == 0) {
        write = FSi_WriteMemCallback;
    }
    self->callbackB = write;
    self->callbackC = self->callbackA;
    self->tableBuffer = 0;
    self->flags |= FS_ARCHIVE_LOADED;
    return 1;
}
