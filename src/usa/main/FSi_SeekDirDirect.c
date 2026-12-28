#include <nitro/types.h>
#include <nitro/fs_inner.h>
#include "../game/file_system.h"

/* Puts a directory reader at the start of the directory with that number. */
void FSi_SeekDirDirect(void *file, s32 dirId) {
    FsFile *self = file;

    self->flags |= FS_FILE_SYNC;
    self->arg.seekDir.archive = self->archive;
    self->arg.seekDir.position = 0;
    self->arg.seekDir.fileId = 0;
    self->arg.seekDir.dirId = (u16)dirId;
    FSi_TranslateCommand(file, FS_COMMAND_SEEK_DIR);
}
