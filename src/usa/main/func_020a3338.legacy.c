#include <nitro/fs.h>

typedef struct {
    char pad_00[0x24];
    int field_24;
    int field_28;
    char pad_2c[0x48 - 0x2c];
} Buf_t;

int func_020a3338(void *a0, char *a1, int a2) {
    Buf_t buf;
    int n;
    char *p;

    n = (a2 != 0) ? 0x200 : 0x20;
    p = a1;
    if (a2 != 0) {
        p = a1 + 0x20;
    }
    if (a0 == 0) {
        return 0;
    }
    FS_InitFile(&buf);
    if (FS_OpenFile(&buf, a0) == 0) {
        return 0;
    }
    if (n != buf.field_28 - buf.field_24) {
        FS_CloseFile(&buf);
        return 0;
    }
    FS_ReadFile(&buf, p, n);
    FS_CloseFile(&buf);
    return 1;
}
