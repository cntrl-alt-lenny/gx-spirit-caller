extern char data_021013f8[];
extern int func_020aaddc(const char *s);
extern int func_02061290(char *s);
extern int func_020a991c(void);
extern int func_020a6d48(int x);

char *func_02061018(char *dst, char *src) {
    int i;
    int prev;
    int len;
    int step;
    int cur;
    int valid;
    int at;
    len = func_020aaddc(data_021013f8);
    valid = func_02061290(src);
    i = 0;
    step = 0;
    for (; i < 32; i++) {
        if (valid == 0 || i == 0 || i == 13) {
            dst[i] = func_020a991c() % 93 + 33;
        } else {
            if (i == 1 || i == 14) prev = src[i];
            else prev = src[i - 1];
            cur = (unsigned char)src[i];
            at = (data_021013f8[(i + cur) % len] + i * cur) % 32;
            dst[i] = func_020a6d48((unsigned char)src[at] ^ data_021013f8[prev * step % len]) % 93 + 33;
        }
        step += 0x4647;
    }
    return dst;
}









