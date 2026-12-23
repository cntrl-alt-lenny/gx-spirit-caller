typedef struct Owner Owner;
extern int data_0219e310;
extern int func_020566c8(Owner **out, int a, int b);

int func_02055ff4(Owner **out, int a, int b) {
    if (data_0219e310 != 1) return 2;
    if (out == 0) return 2;
    return func_020566c8(out, a, b);
}
