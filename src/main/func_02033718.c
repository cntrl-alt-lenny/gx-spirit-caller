typedef struct {
    char          _pad[0xeb4];
    unsigned int  flags;
} obj_02033718_t;

extern int func_020329dc(void *arg, void *ctx);
extern void func_02032ac4(int a, int b, void *o);
extern int func_02046f24(int a, int b, void (*f1)(int a, int b, void *o), obj_02033718_t *o1,
                         int (*f2)(void *arg, void *ctx), obj_02033718_t *o2);

int func_02033718(obj_02033718_t *o, int a, int b) {
    o->flags &= ~0x2000;
    o->flags &= ~0x1000;
    o->flags &= ~0x4000;
    o->flags &= ~0x10000;
    o->flags &= ~0x40000;
    return func_02046f24(a, b, func_02032ac4, o, func_020329dc, o);
}
