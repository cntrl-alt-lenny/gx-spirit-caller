typedef struct {
    char         _0[0xc];
    unsigned int time;
} item_02062164_t;

typedef struct {
    char  _0[0x60];
    void *list;
} obj_02062164_t;

extern int func_020540cc(void *p);
extern void *func_0205405c(char *s, int index);
extern int func_020627c0(obj_02062164_t *o, item_02062164_t *e);

int func_020620f0(obj_02062164_t *o, unsigned int now) {
    item_02062164_t *it;
    int i;
    int n;

    n = func_020540cc(o->list);
    for (i = 0; i < n; i++) {
        it = func_0205405c(o->list, i);
        if (now - it->time > 1000) {
            if (func_020627c0(o, it) == 0) {
                return 0;
            }
        }
    }
    return 1;
}
