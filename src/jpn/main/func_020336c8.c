typedef struct {
    char          _pad[0xeac];
    unsigned int  flags;
} obj_02033718_t;

extern void func_02032988(void);
extern void func_02032a70(void);
extern int func_02046eb8(int a, int b, void (*f1)(void), obj_02033718_t *o1,
                         void (*f2)(void), obj_02033718_t *o2);

int func_020336c8(obj_02033718_t *o, int a, int b) {
    o->flags &= ~0x2000;
    o->flags &= ~0x1000;
    o->flags &= ~0x4000;
    o->flags &= ~0x10000;
    o->flags &= ~0x40000;
    return func_02046eb8(a, b, func_02032a70, o, func_02032988, o);
}
