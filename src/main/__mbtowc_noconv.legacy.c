int __mbtowc_noconv(short *out, char *src, void *ctx) {
    if (src == 0) {
        return 0;
    }
    if (ctx == 0) {
        return -1;
    }
    if (out != 0) {
        *out = *(unsigned char *)src;
    }
    if (*src == 0) {
        return 0;
    }
    return 1;
}
