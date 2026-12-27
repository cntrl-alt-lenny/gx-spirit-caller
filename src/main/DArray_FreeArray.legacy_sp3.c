extern char data_020ffb5c[];
extern char data_020ffb04[];
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern void func_02054314(void *p, int idx);
extern void GsMem_Free(void *block);

void DArray_FreeArray(void *p) {
    int i;

    if (!p) {
        Assert_Fail(data_020ffb5c, data_020ffb04, 0, 0x69);
    }
    for (i = 0; i < *(int *)p; i++) {
        func_02054314(p, i);
    }
    GsMem_Free(*(void **)((char *)p + 0x14));
    GsMem_Free(p);
}
