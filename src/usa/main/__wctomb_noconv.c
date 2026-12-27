int __wctomb_noconv(unsigned char *p, unsigned char b) {
    if (p == 0) {
        return 0;
    }
    *p = b;
    return 1;
}
