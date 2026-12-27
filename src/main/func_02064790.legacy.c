extern int DArray_GetCount(void *array);
extern void *DArray_GetItem(void *array, int index);
extern void DArray_DeleteItem(void *self, int idx);
extern int GsHash_DeleteItem(void *self, void *value);

void func_02064790(void *self) {
    void *inner;
    int n, i;

    if (*(int *)((char *)self + 0x14) != 0) {
        return;
    }
    if (*(int *)((char *)self + 0x24) != 0) {
        return;
    }
    if (*(int *)((char *)self + 0xc) == 7) {
        inner = *(void **)((char *)self + 0x8);
        n = DArray_GetCount(*(void **)((char *)inner + 0x10));
        for (i = 0; i < n; i++) {
            inner = *(void **)((char *)self + 0x8);
            if (self == *(void **)DArray_GetItem(*(void **)((char *)inner + 0x10), i)) {
                inner = *(void **)((char *)self + 0x8);
                DArray_DeleteItem(*(void **)((char *)inner + 0x10), i);
                return;
            }
        }
        return;
    }

    inner = *(void **)((char *)self + 0x8);
    GsHash_DeleteItem(*(void **)((char *)inner + 0xc), &self);
}
