char *func_020aae1c(char *dst, const char *src) {
    char *p = dst;
    while (*p++) {}
    p--;
    while ((*p++ = *src++) != 0) {}
    return dst;
}
