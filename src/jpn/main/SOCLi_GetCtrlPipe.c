typedef struct {
    char _pad[0x64];
    void *f_64;
    void *f_68;
} state_64_68_t;

void *SOCLi_GetCtrlPipe(state_64_68_t *p) {
    void *v = p->f_64;

    if (v == 0) {
        v = p->f_68;
    }
    return v;
}
