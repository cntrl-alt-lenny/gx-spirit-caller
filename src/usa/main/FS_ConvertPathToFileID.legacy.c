#include <nitro/fs.h>
#include "../game/file_system.h"

int FS_ConvertPathToFileID(FsFileId *id, const char *path) {
    char ctx[0x4c];

    FS_InitFile(ctx);
    if (FSi_FindPath((FsFile *)ctx, (const unsigned char *)path, id, 0) != 0) {
        return 1;
    }
    return 0;
}
