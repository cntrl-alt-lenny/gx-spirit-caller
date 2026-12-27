int memcmp(const void *left, const void *right, unsigned int count) {
    const unsigned char *p0 = left;
    const unsigned char *p1 = right;

    while (count != 0) {
        if (*p0++ != *p1++) {
            return (p0[-1] < p1[-1]) ? -1 : 1;
        }
        count--;
    }
    return 0;
}
