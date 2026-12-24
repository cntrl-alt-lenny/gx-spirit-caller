typedef struct {
    char          _pad[0xeb4];
    unsigned int  flags;
} obj_020337b8_t;

extern void func_02032b30(int a, int b, int c, int d, int e, void *o);
extern void func_02032bfc(int a, void *ctx, int c, int d);
extern int func_02046c88(int a, void (*f1)(int a, int b, int c, int d, int e, void *o), obj_020337b8_t *o1, void (*f2)(int a, void *ctx, int c, int d),
                         obj_020337b8_t *o2);

int func_020337b8(obj_020337b8_t *o, int a) {
    o->flags &= ~0x2000;
    o->flags &= ~0x1000;
    o->flags &= ~0x4000;
    o->flags &= ~0x10000;
    o->flags &= ~0x40000;
    return func_02046c88(a, func_02032b30, o, func_02032bfc, o);
}
