#include "../game/file_system.h"
#include <nitro/fs.h>

struct FsFile;

/* Open the file called name: look its ID up, then open by ID. */
int FS_OpenFile(void *file, const char *name) {
    FsFileId id;
    if (FS_ConvertPathToFileID(&id, name) != 0 && FS_OpenFileFast(file, id) != 0) {
        return 1;
    }
    return 0;
}
