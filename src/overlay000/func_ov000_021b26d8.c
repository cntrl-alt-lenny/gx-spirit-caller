/* This caller uses the classifier result forwarded in r0. */
extern int func_020139b4(void);
extern int func_ov000_021b2624(int *args);
extern void func_ov000_021af560(int a, int b, int c);

int func_ov000_021b26d8(int *args) {
    int c = args[2];
    int a = args[0];

    if (args[1] == -1) {
        func_ov000_021b2624(args);
    } else {
        if (c == -1)
            c = func_020139b4();
        if (args[0] == -1)
            a = 1;
        func_ov000_021af560(a, args[1], c);
    }
    return 1;
}
