extern char gGt2AuthKey[];
extern int Runtime_GetStringLength(const char *s);
extern int Gt2_CheckBlockParity(unsigned char *s);
extern int rand(void);
extern int Runtime_AbsoluteInt(int x);

char *Gt2_BuildAuthReply(char *dst, char *src) {
    int i;
    int prev;
    int len;
    int step;
    int cur;
    int valid;
    int at;
    len = Runtime_GetStringLength(gGt2AuthKey);
    valid = Gt2_CheckBlockParity((unsigned char *)src);
    i = 0;
    step = 0;
    for (; i < 32; i++) {
        if (valid == 0 || i == 0 || i == 13) {
            dst[i] = rand() % 93 + 33;
        } else {
            if (i == 1 || i == 14) prev = src[i];
            else prev = src[i - 1];
            cur = (unsigned char)src[i];
            at = (gGt2AuthKey[(i + cur) % len] + i * cur) % 32;
            dst[i] = Runtime_AbsoluteInt((unsigned char)src[at] ^ gGt2AuthKey[prev * step % len]) % 93 + 33;
        }
        step += 0x4647;
    }
    return dst;
}









