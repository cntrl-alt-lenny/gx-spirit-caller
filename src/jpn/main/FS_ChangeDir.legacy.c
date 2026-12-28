#include <nitro/fs.h>
#include "../game/file_system.h"

typedef struct {
    void *f_0;
    unsigned short f_4;
    unsigned short f_6;
    int f_8;
} list_ctl_t;

extern list_ctl_t gFsCurrentDir;

int FS_ChangeDir(const char *name) {
    list_ctl_t out;
    char ctx[0x4c];
    FS_InitFile(ctx);
    if (FSi_FindPath((FsFile *)ctx, (const unsigned char *)name, 0, (FsDirPosition *)&out) == 0) {
        return 0;
    }
    gFsCurrentDir = out;
    return 1;
}
