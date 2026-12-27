typedef struct {
    char         _0[0xc];
    int          state;
    int          f10;
    char         _14[0x8];
    unsigned int start;
    unsigned int timeout;
} obj_020621dc_t;

extern int func_02062888(void *self);
extern void func_02061f30(void *self);
extern int func_02061be8(void *self, int a, void *b, int c);

int func_02062168(obj_020621dc_t *o, unsigned int now) {
    int expired;

    if (o->state < 5) {
        expired = 0;
        if (o->f10 != 0) {
            if (o->timeout != 0 && now - o->start > o->timeout) {
                expired = 1;
            }
        } else if (o->state < 4 && now - o->start > 60000) {
            expired = 1;
        }
        if (expired) {
            func_02062888(o);
            func_02061f30(o);
            if (func_02061be8(o, 6, 0, 0) == 0) {
                return 0;
            }
        }
    }
    return 1;
}
