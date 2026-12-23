int func_020a734c(const void *a, const void *b, unsigned int count) {
    const unsigned char *p0 = a;
    const unsigned char *p1 = b;

    while (count != 0) {
        if (*p0++ != *p1++) {
            return (p0[-1] < p1[-1]) ? -1 : 1;
        }
        count--;
    }
    return 0;
}
