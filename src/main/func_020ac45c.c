/* func_020ac45c: thunk — `func_020ac37c` with r1 = mov #0x0. */

extern int func_020ac37c(int a, int b);

int func_020ac45c(int a) {
    return func_020ac37c(a, 0x0);
}
