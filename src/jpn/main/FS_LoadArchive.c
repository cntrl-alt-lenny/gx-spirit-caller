extern int FSi_WriteMemCallback(int *a0, int a1, int a2, int a3);
extern int FSi_ReadMemCallback(int *a0, int a1, int a2, int a3);

typedef struct {
    char pad0[0x1c];
    unsigned int flags;
    char pad1[0x28 - 0x20];
    int f28;
    int f2c;
    int f30;
    int f34;
    int f38;
    volatile int f3c;
    volatile int f40;
    int f44;
    void *volatile cb_a;
    void *cb_b;
    void *cb_c;
} Dev;

int FS_LoadArchive(Dev *archive, int image, int fatOffset, int fatSize, int nameOffset,
    int nameSize, void *cb_a, void *cb_b) {
    void *c1;
    void *c2;
    archive->f28 = image;
    archive->f30 = fatSize;
    archive->f3c = fatOffset;
    archive->f2c = archive->f3c;
    archive->f38 = nameSize;
    archive->f40 = nameOffset;
    archive->f34 = archive->f40;
    c1 = cb_a;
    if (c1 == 0) {
        c1 = FSi_ReadMemCallback;
    }
    archive->cb_a = c1;
    c2 = cb_b;
    if (c2 == 0) {
        c2 = FSi_WriteMemCallback;
    }
    archive->cb_b = c2;
    archive->cb_c = archive->cb_a;
    archive->f44 = 0;
    archive->flags |= 2;
    return 1;
}
