typedef struct {
    char          _pad[0xeac];
    unsigned int  flags;
} obj_02033864_t;

extern int func_02046a74(void);
extern int func_02046b3c(void);

int func_02033814(obj_02033864_t *o) {
    int r;

    if (o->flags & 0x10000) {
        return 0;
    }
    if (func_02046a74() > 1) {
        o->flags |= 0x10000;
    }
    r = func_02046b3c();
    if (r != 0) {
        o->flags &= ~0x10000;
    }
    return r;
}
