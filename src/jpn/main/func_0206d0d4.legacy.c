extern int func_0206caf8(void *self, int u1, int u2, unsigned short *port, unsigned int *addr, int a6);
extern int func_0206d03c(void *self, int u1, int u2, unsigned short *port, unsigned int *addr, int a6);
extern void func_0206cc98(void *self);

int func_0206d0d4(void *self, int u1, int u2, unsigned short *port, unsigned int *addr, int a6, int flags) {
    char *p64 = *(char **)((char *)self + 0x64);
    signed char saved;
    int gate;
    int ret;

    gate = (flags & 2) && (p64 != 0);

    if (gate) {
        saved = *(signed char *)(p64 + 0xfe);
        *(signed char *)(p64 + 0xfe) = 1;
    }

    if (*(signed char *)((char *)self + 0x73) == 1) {
        ret = func_0206caf8(self, u1, u2, port, addr, a6);
    } else {
        ret = func_0206d03c(self, u1, u2, port, addr, a6);
        if (ret >= 0) {
            func_0206cc98(self);
        }
    }

    if (gate) {
        *(signed char *)(p64 + 0xfe) = saved;
    }

    return ret;
}
