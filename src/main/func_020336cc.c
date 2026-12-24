typedef struct {
    char          _pad[0xeb4];
    unsigned int  flags;
} obj_020336cc_t;

extern void func_02032998(void *arg, int index, void *context);
extern void func_02032c78(int a, int b, void *o);
extern void func_02032a00(int a, int b, int c, void *ctx);
extern int func_02046fc4(int a, void (*f1)(int a, int b, void *o), obj_020336cc_t *o1, void (*f2)(int a, int b, int c, void *ctx),
                          obj_020336cc_t *o2, void (*f3)(void *arg, int index, void *context), obj_020336cc_t *o3);

int func_020336cc(obj_020336cc_t *o) {
    int r = func_02046fc4(0, func_02032c78, o, func_02032a00, o, func_02032998, o);
    o->flags |= 0x200;
    return r;
}
