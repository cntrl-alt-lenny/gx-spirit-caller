extern int DArray_GetCount(void *array);
extern void *DArray_GetItem(void *array, int index);
extern int GsServer_GetAddress(void *p);
extern int func_0206893c(void *p);

int func_0206b688(char *a, int b, int c) {
    int count = DArray_GetCount(*(void **)(a + 4));
    void *item;
    int i;

    for (i = 0; i < count; i++) {
        void **elem = (void **)DArray_GetItem(*(void **)(a + 4), i);
        item = *elem;
        if (GsServer_GetAddress(item) == b) {
            if (func_0206893c(item) == c) {
                return i;
            }
        }
    }
    return -1;
}
