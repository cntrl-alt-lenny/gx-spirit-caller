extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern int DArray_GetCount(void *array);
extern int func_02057f3c(void *ctx, int sock, const void *a2, int a3, int *done, int *result, char *name);
extern int func_020581a8(void *ctx, void *p, signed char b);

extern char data_021001cc[];
extern char data_021000d0[];
extern char data_021001f0[];

int func_02057e60(void *arg0, void *arg1, int arg2) {
    int result;

    if (*(int *)((char *)arg1 + 0x28) == 0) {
        Assert_Fail(data_021001cc, data_021000d0, 0, 0xde);
    }
    if ((*(int *)((char *)arg1 + 0x30) - *(int *)((char *)arg1 + 0x34)) != 0) {
        goto tail;
    }
    if (DArray_GetCount(*(void **)((char *)arg1 + 0x38)) != 0) {
        goto tail;
    }
    {
        int out1, out2;
        result = func_02057f3c(arg0, *(int *)((char *)arg1 + 0x8), &arg2, 1, &out1, &out2, data_021001f0);
        if (result != 0) {
            return result;
        }
        if (out2 != 0) {
            return 0;
        }
    }
tail:
    return func_020581a8(arg0, (char *)arg1 + 0x28, *(signed char *)&arg2);
}
