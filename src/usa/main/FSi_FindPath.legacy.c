#include <nitro/fs_inner.h>
#include "../game/file_system.h"

static inline int has_flag(FSArchive *archive) {
    return (archive->flags & FS_ARCHIVE_LOADED) ? 1 : 0;
}

/* A leading slash selects the root. A short name followed by a colon selects an archive. */
int FSi_FindPath(FsFile *file, const unsigned char *name, void *fileId, FsDirPosition *dir) {
    FsDirPosition path;
    int i;
    FSArchive *archive;

    if (*name == '/' || *name == '\\') {
        path.archive = gFsCurrentDir.archive;
        path.dirId = 0;
        path.position = 0;
        path.fileId = 0;
        name++;
    } else {
        path = gFsCurrentDir;
        for (i = 0; i <= 3; i++) {
            if (name[i] == 0 || name[i] == '/' || name[i] == '\\') {
                break;
            }
            if (name[i] == ':') {
                archive = FS_FindArchive((const char *)name, i);
                if (archive == 0) {
                    return 0;
                }
                if (has_flag(archive) == 0) {
                    return 0;
                }
                path.archive = archive;
                path.position = 0;
                path.fileId = 0;
                path.dirId = 0;
                name += i + 1;
                if (*name == '/' || *name == '\\') {
                    name++;
                }
                break;
            }
        }
    }
    file->archive = path.archive;
    file->arg.find.path = name;
    file->arg.find.start = path;
    if (dir != 0) {
        file->arg.find.directory = 1;
        file->arg.find.out = dir;
    } else {
        file->arg.find.directory = 0;
        file->arg.find.out = fileId;
    }
    return FSi_SendCommand(file, FS_COMMAND_FIND_PATH);
}
