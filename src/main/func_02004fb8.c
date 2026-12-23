extern void func_02003b14(int *, int, int, int, int, int);
extern int func_02004ef4(int a, int b, int c, int d, int e, int f, void *fn);

int func_02004fb8(int a, int b, int c, int d, int e) {
    return func_02004ef4(a, b, 0, c, d, e, func_02003b14);
}
