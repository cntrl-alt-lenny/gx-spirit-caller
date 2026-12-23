typedef struct Obj { char pad[8]; int f8; int fc; } Obj;
extern int func_0206e430(int param0);
extern int func_02093714(void); /* Assembly wrapper returns processor mode in r0. */
extern int func_020925a4(Obj *o);
extern void func_020926d0(char *self);
extern void func_02092660(void *self);
extern int func_0206d0d4(void *self, int u1, int u2, unsigned short *port, unsigned int *addr, int a6, int flags);
static inline int is_valid(void *self) {
    int valid = 0;
    if (self) valid = ((*(short *)((char *)self + 0x70) & 1) != 0);
    return valid;
}
int func_0206d17c(void *self, int a, int b, unsigned short *port, unsigned int *addr, int flags) {
    char *p;
    int mode;
    int ret;
    int valid;
    int special;
    if (func_0206e430((int)self)) return -28;
    if ((flags & 4) || *(signed char *)((char *)self + 0x72) == 0) {
        if (*(signed char *)((char *)self + 0x73) == 4) return -28;
        mode = 0;
    } else {
        if (func_02093714() == 18) return -28;
        mode = 1;
    }
    valid = is_valid(self);
    if (valid == 0) return -39;
    special = 1;
    if (*(signed char *)((char *)self + 0x73) != 0 && *(signed char *)((char *)self + 0x73) != 4) special = 0;
    if (special) {
        if (!(*(volatile short *)((char *)self + 0x70) & 4) || (*(volatile short *)((char *)self + 0x70) & 8)) return -56;
    }
    p = *(char **)((char *)self + 0x64);
    if (!(mode & 1)) {
        if (!func_020925a4((Obj *)(p + 0xe0))) return -6;
    } else {
        func_020926d0(p + 0xe0);
    }
    ret = func_0206d0d4(self, a, b, port, addr, mode, flags);
    func_02092660(p + 0xe0);
    return ret;
}





