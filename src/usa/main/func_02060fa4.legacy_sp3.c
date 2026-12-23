extern char data_02101318[];
extern int func_020aace8(const char *s);
extern int func_0206121c(char *s);
extern int func_020a9828(void);
extern int func_020a6c54(int x);

char *func_02060fa4(char *dst, char *src) {
    int i;
    int prev;
    int len;
    int step;
    int cur;
    int valid;
    int at;
    len = func_020aace8(data_02101318);
    valid = func_0206121c(src);
    i = 0;
    step = 0;
    for (; i < 32; i++) {
        if (valid == 0 || i == 0 || i == 13) {
            dst[i] = func_020a9828() % 93 + 33;
        } else {
            if (i == 1 || i == 14) prev = src[i];
            else prev = src[i - 1];
            cur = (unsigned char)src[i];
            at = (data_02101318[(i + cur) % len] + i * cur) % 32;
            dst[i] = func_020a6c54((unsigned char)src[at] ^ data_02101318[prev * step % len]) % 93 + 33;
        }
        step += 0x4647;
    }
    return dst;
}









