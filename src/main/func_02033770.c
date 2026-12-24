typedef struct {
    char          _pad[0xeb4];
    unsigned int  flags;
} obj_02033770_t;

extern void func_02032b30(int a, int b, int c, int d, int e, void *o);
extern void func_02032bfc(int a, void *ctx, int c, int d);
extern int func_02046e80(int a, void (*f1)(int a, int b, int c, int d, int e, void *o), obj_02033770_t *o1, void (*f2)(int a, void *ctx, int c, int d),
                         obj_02033770_t *o2);

int func_02033770(obj_02033770_t *o, int a) {
    o->flags &= ~0x2000;
    o->flags &= ~0x1000;
    o->flags &= ~0x4000;
    o->flags &= ~0x10000;
    o->flags &= ~0x40000;
    o->flags &= ~0x40000;
    return func_02046e80(a, func_02032b30, o, func_02032bfc, o);
}
