#include "game/file_system.h"

#include <nitro/fs_inner.h>

int FS_OpenFileDirect(FsFile *file, FSArchive *archive, int start, int end, int id) {
    file->archive = archive;
    file->arg.openDirect.id = id;
    file->arg.openDirect.top = start;
    file->arg.openDirect.bottom = end;
    if (FSi_SendCommand(file, FS_COMMAND_OPEN_DIRECT) == 0) {
        return 0;
    }
    file->flags |= FS_FILE_IS_FILE;
    file->flags &= ~FS_FILE_IS_DIR;
    return 1;
}
