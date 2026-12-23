typedef struct {
    char          _pad[0xeac];
    unsigned int  flags;
} obj_020337b8_t;

extern void func_02032adc(void);
extern void func_02032ba8(void);
extern int func_02046c1c(int a, void (*f1)(void), obj_020337b8_t *o1, void (*f2)(void),
                         obj_020337b8_t *o2);

int func_02033768(obj_020337b8_t *o, int a) {
    o->flags &= ~0x2000;
    o->flags &= ~0x1000;
    o->flags &= ~0x4000;
    o->flags &= ~0x10000;
    o->flags &= ~0x40000;
    return func_02046c1c(a, func_02032adc, o, func_02032ba8, o);
}
