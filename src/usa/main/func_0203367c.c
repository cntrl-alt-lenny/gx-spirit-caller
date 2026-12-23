typedef struct {
    char          _pad[0xeac];
    unsigned int  flags;
} obj_020336cc_t;

extern void func_02032944(void);
extern void func_02032c24(void);
extern void func_020329ac(void);
extern int func_02046f58(int a, void (*f1)(void), obj_020336cc_t *o1, void (*f2)(void),
                          obj_020336cc_t *o2, void (*f3)(void), obj_020336cc_t *o3);

int func_0203367c(obj_020336cc_t *o) {
    int r = func_02046f58(0, func_02032c24, o, func_020329ac, o, func_02032944, o);
    o->flags |= 0x200;
    return r;
}
