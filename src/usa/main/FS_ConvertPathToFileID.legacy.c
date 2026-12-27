#include <nitro/fs.h>

typedef struct {
    int a, b;
} Pair;

extern int FSi_FindPath(void *ctx, const char *name, Pair *fileId, void *out);

int FS_ConvertPathToFileID(Pair *out, const char *name) {
    char ctx[0x4c];

    FS_InitFile(ctx);
    if (FSi_FindPath(ctx, name, out, 0) != 0) {
        return 1;
    }
    return 0;
}
