/* This caller uses the classifier result forwarded in r0. */
extern int func_02013980(void);
extern int func_ov000_021b2538(int *args);
extern void func_ov000_021af474(int a, int b, int c);

int func_ov000_021b25ec(int *args) {
    int c = args[2];
    int a = args[0];

    if (args[1] == -1) {
        func_ov000_021b2538(args);
    } else {
        if (c == -1)
            c = func_02013980();
        if (args[0] == -1)
            a = 1;
        func_ov000_021af474(a, args[1], c);
    }
    return 1;
}
