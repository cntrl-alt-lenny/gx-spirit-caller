extern void GsMem_Free(void *block);
extern void GsHash_FreeTable(void *self);
extern void func_02058654(void *self, int flag);

void func_02056680(void **a0) {
    char *p = *(char **)a0;

    func_02058654(a0, 1);
    GsMem_Free(*(void **)(p + 0x460));
    *(void **)(p + 0x460) = 0;
    GsHash_FreeTable(*(void **)(p + 0x428));
    GsMem_Free(p);
    *a0 = 0;
}
