/* func_02068c6c: thunk — `GsMem_Free(*(int *)(p + 0x0))`. */

extern void GsMem_Free(int v);

void func_02068c6c(int *p) {
    GsMem_Free(*(int *)((char *)p + 0x0));
}
