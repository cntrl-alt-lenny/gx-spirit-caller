/* func_0206b660: thunk — `DArray_GetCount(*(int *)(p + 0x4))`. */

extern int DArray_GetCount(int v);

int func_0206b660(int *p) {
    return DArray_GetCount(*(int *)((char *)p + 0x4));
}
