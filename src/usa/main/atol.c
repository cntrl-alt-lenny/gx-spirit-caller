extern int strtol(const char *str, char **endptr, int base);

int atol(const char *text) {
    return strtol(text, 0, 0xa);
}
