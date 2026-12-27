extern char data_0210133c[];
extern char data_02101344[];
extern int Gs_GetMilliseconds(void);
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern int func_020a9828(void);
extern void func_020a985c(unsigned int seed);

unsigned char *func_020610dc(unsigned char *s) {
    int i;
    int state;


    if (s == 0) Assert_Fail(data_0210133c, data_02101344, 0, 0x2b);
    /* The existing seed setter takes void * and stores that word unchanged. */
    func_020a985c(Gs_GetMilliseconds());
    s[0] = func_020a9828() % 93 + 33;
    state = 0;
    for (i = 1; i < 32; i++) {
        state = state ^ ((i ^ s[i - 1]) & 1) ^ (s[0] & 1) ^
            ((unsigned int)s[0] < 0x4f ? 1 : 0) ^
            ((unsigned int)s[i - 1] < (unsigned int)s[0] ? 1 : 0);
        s[i] = func_020a9828() % 93 + 33;
        if ((state != 0 && (s[i] & 1) == 0) || (state == 0 && (s[i] & 1) == 1)) s[i]++;
    }
    return s;
}





















