char *STD_CopyString(char *dst, const char *src) {
    char *result = dst;
    while (*src) {
        *dst++ = *src++;
    }
    *dst = 0;
    return result;
}
