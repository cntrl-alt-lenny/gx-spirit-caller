typedef struct {
    char  _0[0x4];
    void *list;
} obj_0206b778_t;

extern int func_020540cc(void *p);
extern void *func_0205405c(char *s, int index);

int func_0206b704(obj_0206b778_t *o, int key) {
    int n = func_020540cc(o->list);
    int i;

    for (i = 0; i < n; i++) {
        if (key == *(int *)func_0205405c(o->list, i)) {
            return i;
        }
    }
    return -1;
}
