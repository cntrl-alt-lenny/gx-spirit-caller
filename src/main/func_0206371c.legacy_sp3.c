typedef struct {
    char           _0[0x8];
    unsigned short seq;
} elem_0206371c_t;

typedef struct {
    char  _0[0x60];
    void *list;
} obj_0206371c_t;

extern unsigned int func_020644a4(unsigned char *data, int offset);
extern int func_020643d8(void *self);
extern int DArray_GetCount(void *array);
extern void *DArray_GetItem(char *array, int index);
extern int func_02064480(unsigned int a, unsigned int b);
extern int func_02062834(obj_0206371c_t *o, elem_0206371c_t *e);

int func_0206371c(obj_0206371c_t *o, unsigned char *p, int len) {
    elem_0206371c_t *e;
    unsigned int lo;
    unsigned int hi;
    int n;
    int i;

    lo = func_020644a4(p, 0);
    if (len == 2) {
        hi = lo;
    } else if (len == 4) {
        hi = func_020644a4(p, 2);
    } else {
        return func_020643d8(o) != 0;
    }
    n = DArray_GetCount(o->list);
    for (i = 0; i < n; i++) {
        e = DArray_GetItem(o->list, i);
        if (func_02064480(e->seq, lo) >= 0 && func_02064480(e->seq, hi) <= 0) {
            if (func_02062834(o, e) == 0) {
                return 0;
            }
        }
    }
    return 1;
}
