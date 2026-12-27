/* func_02068c6c: thunk — `GsMem_Free(*(void **)p)`. */

extern void GsMem_Free(void *block);

void func_02068c6c(int *p) {
    GsMem_Free(*(void **)p);
}
