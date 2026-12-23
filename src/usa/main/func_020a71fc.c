/* The existing void definition discards the callback result; this caller uses r0. */
extern int func_020a7158(int a, int b);
extern char *func_020aadcc(char *dst, const char *src, unsigned int n);

unsigned int func_020a71fc(char *dst, const unsigned short *src, unsigned int size) {
    char *out;
    unsigned int used = 0;
    int count;
    int buf;
    if (dst == 0 || src == 0) return 0;
    do {
        if (*src == 0) {
            dst[used] = 0;
            break;
        }
        out = (char *)&buf;
        count = func_020a7158((int)out, *src++);
        if (used + count > size) break;
        func_020aadcc(dst + used, out, count);
        used += count;
    } while (used <= size);
    return used;
}








