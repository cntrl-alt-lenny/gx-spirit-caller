typedef struct {
    char  _0[0x4];
    void *list;
} obj_0206b778_t;

extern int DArray_GetCount(void *array);
extern void *DArray_GetItem(char *array, int index);

int func_0206b778(obj_0206b778_t *o, int key) {
    int n = DArray_GetCount(o->list);
    int i;

    for (i = 0; i < n; i++) {
        if (key == *(int *)DArray_GetItem(o->list, i)) {
            return i;
        }
    }
    return -1;
}
