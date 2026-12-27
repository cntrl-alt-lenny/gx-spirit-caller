extern int func_020a6d58(int dst, int size, int count, int d);

int __FileWrite(int a, int b, int c) {
    int r = a;

    if (c != func_020a6d58(b, 1, c, a)) {
        r = 0;
    }
    return r;
}
