#include <nitro/fs.h>

typedef struct {
    void *f_0;
    unsigned short f_4;
    unsigned short f_6;
    int f_8;
} list_ctl_t;

extern list_ctl_t data_021a822c;
extern int FSi_FindPath(void *ctx, const char *name, int a2, void *buf);

int FS_ChangeDir(const char *name) {
    list_ctl_t out;
    char ctx[0x4c];
    FS_InitFile(ctx);
    if (FSi_FindPath(ctx, name, 0, &out) == 0) {
        return 0;
    }
    data_021a822c = out;
    return 1;
}
