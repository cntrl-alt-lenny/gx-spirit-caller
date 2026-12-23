extern int func_0209bfac(void);
extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int);
extern void func_020919a4(void *);
extern void func_02093c50(int);
extern int func_0209cdb0(void *);
extern void func_0209c9e4(void *);
extern void func_0209c228(int);
extern void func_0209cb9c(void *);
typedef struct { char p0[0x1c]; int b,c,d,a; char p2c[0xc]; int e,f; char p40[0xc4]; int owner; char p108[4]; char queue[8]; int flags; } Core;
extern Core data_021a83e0;
extern int data_021a8a00;
extern char data_021a8a20[];
extern int data_021a62f0[];
void func_0209ca74(unsigned int a, int b, void *c, int d, void (*e)(void *), void *f, int g) {
    Core *const base = &data_021a83e0;
    void *request = data_021a8a20;
    int saved;
    int flags;
    func_0209bfac();
    saved = OS_DisableIrq();
    flags = base->flags;
    while (flags & 4) {
        func_020919a4(base->queue);
        flags = base->flags;
    }
    base->flags |= 4;
    base->e = (int)e;
    base->f = (int)f;
    OS_RestoreIrq(saved);
    base->a = a;
    base->b = b + data_021a8a00;
    base->c = (int)c;
    base->d = d;
    if (a <= 3) func_02093c50(a);
    if (func_0209cdb0(request)) {
        if (g) return;
        func_0209c9e4((void *)g);
        return;
    }
    if (g) {
        func_0209c228((int)func_0209cb9c);
        return;
    }
    base->owner = data_021a62f0[1];
    func_0209cb9c(base);
}








