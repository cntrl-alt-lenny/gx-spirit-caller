extern int DArray_GetCount(void *array);
extern void *DArray_GetItem(void *array, int index);
extern int GsServer_GetAddress(void *p);
extern int func_020689b0(void *p);

int func_0206b6fc(char *a, int b, int c) {
    int count = DArray_GetCount(*(void **)(a + 4));
    void *item;
    int i;

    for (i = 0; i < count; i++) {
        void **elem = (void **)DArray_GetItem(*(void **)(a + 4), i);
        item = *elem;
        if (GsServer_GetAddress(item) == b) {
            if (func_020689b0(item) == c) {
                return i;
            }
        }
    }
    return -1;
}
