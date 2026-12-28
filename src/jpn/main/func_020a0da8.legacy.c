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

extern void OS_HaltForever(void);
extern void FS_InitFile(void *obj);
extern int FS_FindArchive(void *a, int b);
extern int FS_OpenFileDirect(void *self, int a1, int a2, int a3, int a4);
extern int FS_ReadFile(void *file, void *dst, int length);
extern int FS_CloseFile(void *self);

int Mb_ReadGameBlock(A0_t *a0) {
    P4_t *request = a0->field_10;
    P5_t *p5 = a0->field_14;
    char local[0x48];
    int node;
    int start;

    FS_InitFile(local);
    start = request->field_0;
    node = FS_FindArchive((char *)p5 + 0x10, p5->field_14);
    if (FS_OpenFileDirect(local, node, start, start + request->field_4, -1) != 0) {
        if (FS_ReadFile(local, (void *)request->field_8, request->field_4) == request->field_4) {
            request->field_c = 2;
        }
        FS_CloseFile(local);
    }
    int state = request->field_c;

    if (state == 2) {
        return state;
    }
    OS_HaltForever();
}
