/* func_020ac45c: thunk — `func_020ac37c` with r1 = mov #0x0. */

extern double func_020ac37c(const char *str, char **endptr);

double func_020ac45c(const char *str) {
    return func_020ac37c(str, 0);
}
