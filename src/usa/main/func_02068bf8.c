/* func_02068bf8: thunk — `GsMem_Free(*(void **)p)`. */

extern void GsMem_Free(void *block);

void func_02068bf8(int *p) {
    GsMem_Free(*(void **)p);
}
