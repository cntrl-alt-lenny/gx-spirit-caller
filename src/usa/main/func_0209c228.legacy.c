extern void func_02091734(void *thread, int a);
extern void func_020918f0(void *thread);

typedef struct {
    char pad0[0x40];
    int f40;
    char thread[0x104 - 0x44];
    void *f104;
    int f108;
    char pad10c[0x114 - 0x10c];
    unsigned int flags;
} Core;

extern Core data_021a83e0;

void func_0209c228(int a) {
    Core *const c = &data_021a83e0;
    func_02091734(c->thread, c->f108);
    c->f104 = c->thread;
    c->f40 = a;
    c->flags |= 8;
    func_020918f0(c->thread);
}
