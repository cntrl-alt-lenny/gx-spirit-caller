extern void func_020a6c60(const char *expr, const char *file, const char *func, int line);
extern int func_020540cc(int v);
extern int func_02057ec8(void *ctx, int sock, const void *a2, int a3, int *done, int *result, char *name);
extern int func_02058134(void *a0, void *p, signed char b);

extern char data_021000ec[];
extern char data_020ffff0[];
extern char data_02100110[];

int func_02057dec(void *arg0, void *arg1, int arg2, int arg3) {
    int result;

    if (*(int *)((char *)arg1 + 0x28) == 0) {
        func_020a6c60(data_021000ec, data_020ffff0, 0, 0xde);
    }
    if ((*(int *)((char *)arg1 + 0x30) - *(int *)((char *)arg1 + 0x34)) != 0) {
        goto tail;
    }
    if (func_020540cc(*(int *)((char *)arg1 + 0x38)) != 0) {
        goto tail;
    }
    {
        int out1, out2;
        result = func_02057ec8(arg0, *(int *)((char *)arg1 + 0x8), &arg2, 1, &out1, &out2, data_02100110);
        if (result != 0) {
            return result;
        }
        if (out2 != 0) {
            return 0;
        }
    }
tail:
    return func_02058134(arg0, (char *)arg1 + 0x28, *(signed char *)&arg2);
}
