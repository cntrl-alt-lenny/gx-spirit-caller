unsigned char *dns_skipname(unsigned char *p) {
    unsigned char c;

    c = *p++;
    if (c == 0) {
        return p;
    }
    do {
        if ((c & 0xc0) == 0xc0) {
            return p + 1;
        }
        p += c;
        c = *p++;
    } while (c != 0);
    return p;
}
