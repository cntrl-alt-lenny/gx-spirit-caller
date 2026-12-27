#include <nitro/fs.h>

typedef struct {
    char pad_00[0x14];
    int field_14;
} P5_t;

typedef struct {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
} P4_t;

typedef struct {
    char pad_00[0x10];
    P4_t *field_10;
    P5_t *field_14;
} A0_t;

extern int FS_FindArchive(void *name, int length);
extern int FS_OpenFileDirect(void *file, int archive, int start, int end, int a4);

int func_020a0e9c(A0_t *a0) {
    P4_t *p4 = a0->field_10;
    P5_t *p5 = a0->field_14;
    char local[0x48];
    int node;
    int fc;
    int v0;

    FS_InitFile(local);
    v0 = p4->field_0;
    node = FS_FindArchive((char *)p5 + 0x10, p5->field_14);
    if (FS_OpenFileDirect(local, node, v0, v0 + p4->field_4, -1) != 0) {
        if (FS_ReadFile(local, (void *)p4->field_8, p4->field_4) == p4->field_4) {
            p4->field_c = 2;
        }
        FS_CloseFile(local);
    }
    fc = p4->field_c;
    if (fc != 2) {
        p4->field_0 = 0;
        fc = 2;
        p4->field_c = fc;
    }
    return fc;
}
