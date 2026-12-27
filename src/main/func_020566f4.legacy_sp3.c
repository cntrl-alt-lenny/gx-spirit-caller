extern void GsMem_Free(void *block);
extern void GsHash_FreeTable(void *self);
extern void func_020586c8(void *self, int flag);

void func_020566f4(void **a0) {
    char *p = *(char **)a0;

    func_020586c8(a0, 1);
    GsMem_Free(*(void **)(p + 0x460));
    *(void **)(p + 0x460) = 0;
    GsHash_FreeTable(*(void **)(p + 0x428));
    GsMem_Free(p);
    *a0 = 0;
}
