extern char gGt2BufferAssertText[];
extern char gGt2AuthFileName[];
extern int Gs_GetMilliseconds(void);
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern int rand(void);
extern void Runtime_SetRandomSeed(unsigned int seed);

unsigned char *Gt2_MakeChallenge(unsigned char *s) {
    int i;
    int state;


    if (s == 0) Assert_Fail(gGt2BufferAssertText, gGt2AuthFileName, 0, 0x2b);
    /* The existing seed setter takes void * and stores that word unchanged. */
    Runtime_SetRandomSeed(Gs_GetMilliseconds());
    s[0] = rand() % 93 + 33;
    state = 0;
    for (i = 1; i < 32; i++) {
        state = state ^ ((i ^ s[i - 1]) & 1) ^ (s[0] & 1) ^
            ((unsigned int)s[0] < 0x4f ? 1 : 0) ^
            ((unsigned int)s[i - 1] < (unsigned int)s[0] ? 1 : 0);
        s[i] = rand() % 93 + 33;
        if ((state != 0 && (s[i] & 1) == 0) || (state == 0 && (s[i] & 1) == 1)) s[i]++;
    }
    return s;
}





















