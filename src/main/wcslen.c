int wcslen(const unsigned short *s) {
    int n = -1;
    do {
        n++;
    } while (*s++);
    return n;
}
