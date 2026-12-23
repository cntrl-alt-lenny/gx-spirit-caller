/* atol: atoi-style thunk — `strtol(s, 0, 0xa)` (strtol). */

extern int strtol(const char *str, char **endptr, int base);

int atol(const char *s) {
    return strtol(s, 0, 0xa);
}
