typedef struct {
    char          _pad[0xeac];
    unsigned int  flags;
} obj_020338b8_t;

extern int func_02046a74(void);
extern int func_02033814(obj_020338b8_t *o);

int func_02033868(obj_020338b8_t *o) {
    if (func_02046a74() > 1) {
        func_02033814(o);
    }
    o->flags &= ~0x2000;
    o->flags &= ~0x1000;
    o->flags &= ~0x4000;
    o->flags &= ~0x10000;
    o->flags &= ~0x40000;
    return 0;
}
