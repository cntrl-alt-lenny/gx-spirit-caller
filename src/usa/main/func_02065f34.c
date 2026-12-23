typedef struct {
    char _0[0x8];
    int  key;
} entry_02065fa8_t;

extern void *data_0219e888;
extern int func_020540cc(void *p);
extern void *func_0205405c(char *s, int index);

entry_02065fa8_t *func_02065f34(int key) {
    entry_02065fa8_t *e;
    int i;

    if (data_0219e888 == 0) {
        return 0;
    }
    for (i = 0; i < func_020540cc(data_0219e888); i++) {
        e = func_0205405c(data_0219e888, i);
        if (e->key == key) {
            return e;
        }
    }
    return 0;
}
