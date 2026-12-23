typedef struct {
    char pad[0x54];
    int (*proc)(void *archive, int command);
    unsigned int flags;
} T_02097238;

void FS_SetArchiveProc(T_02097238 *p, int (*proc)(void *archive, int command), unsigned int flags) {
    if (flags == 0) {
        proc = 0;
    } else if (proc == 0) {
        flags = 0;
    }
    p->proc = proc;
    p->flags = flags;
}
