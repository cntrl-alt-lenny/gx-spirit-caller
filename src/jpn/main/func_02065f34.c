typedef struct {
    char _0[0x8];
    int  key;
} entry_02065fa8_t;

extern void *data_0219e888;
extern int DArray_GetCount(void *array);
extern void *DArray_GetItem(char *array, int index);

entry_02065fa8_t *func_02065f34(int key) {
    entry_02065fa8_t *e;
    int i;

    if (data_0219e888 == 0) {
        return 0;
    }
    for (i = 0; i < DArray_GetCount(data_0219e888); i++) {
        e = DArray_GetItem(data_0219e888, i);
        if (e->key == key) {
            return e;
        }
    }
    return 0;
}
