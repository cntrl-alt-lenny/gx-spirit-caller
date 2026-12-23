typedef struct {
    char           _0[0xd0b];
    unsigned char  lo : 4;
    unsigned char  retries : 4;
    char           _d0c[0x5];
    signed char    slot;
    char           _d12[0x4];
    unsigned short mask;
} game_0203e400_t;

extern int func_0203e204(int a0);
extern signed char func_0203ea58(int k);
extern int func_0203e820(game_0203e400_t *g);

int func_0203e3b0(game_0203e400_t *g) {
    if (g->mask != 0 && func_0203e204(2) != 0) {
        g->slot = func_0203ea58(0);
        return 5;
    }
    if (g->retries >= 1) {
        return 6;
    }
    return func_0203e820(g);
}
