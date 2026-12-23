/* func_020acd0c: atoi-style thunk — `func_020acc44(s, 0, 0xa)` (strtol). */

extern int func_020acc44(const char *str, char **endptr, int base);

int func_020acd0c(const char *s) {
    return func_020acc44(s, 0, 0xa);
}
