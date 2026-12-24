/* func_020ac368: thunk — `func_020ac288` with r1 = mov #0x0. */

extern double func_020ac288(const char *str, char **endptr);

double func_020ac368(const char *str) {
    return func_020ac288(str, 0);
}
