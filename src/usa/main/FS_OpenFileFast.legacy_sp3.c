#include <nitro/fs_inner.h>
#include "../game/file_system.h"

int FS_OpenFileFast(FsFile *file, FsFileId id) {
    if (id.archive == 0) {
        return 0;
    }
    file->archive = id.archive;
    file->arg.openById = id;
    if (FSi_SendCommand(file, FS_COMMAND_OPEN_BY_ID) == 0) {
        return 0;
    }
    file->flags |= FS_FILE_IS_FILE;
    file->flags &= ~FS_FILE_IS_DIR;
    return 1;
}
