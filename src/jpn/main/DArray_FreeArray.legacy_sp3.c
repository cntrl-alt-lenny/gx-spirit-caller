extern char data_020ffa7c[];
extern char data_020ffa24[];
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern void func_020542a0(void *p, int idx);
extern void GsMem_Free(void *block);

void DArray_FreeArray(void *p) {
    int i;

    if (!p) {
        Assert_Fail(data_020ffa7c, data_020ffa24, 0, 0x69);
    }
    for (i = 0; i < *(int *)p; i++) {
        func_020542a0(p, i);
    }
    GsMem_Free(*(void **)((char *)p + 0x14));
    GsMem_Free(p);
}
