/* func_0206b660: thunk — `DArray_GetCount(*(void **)(p + 0x4))`. */

extern int DArray_GetCount(void *array);

int func_0206b660(int *p) {
    return DArray_GetCount(*(void **)((char *)p + 0x4));
}
