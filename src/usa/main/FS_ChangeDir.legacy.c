#include <nitro/fs.h>
#include "../game/file_system.h"

int FS_ChangeDir(const char *name) {
    FsDirPosition out;
    char ctx[0x4c];
    FS_InitFile(ctx);
    if (FSi_FindPath((FsFile *)ctx, (const unsigned char *)name, 0, &out) == 0) {
        return 0;
    }
    gFsCurrentDir = out;
    return 1;
}
