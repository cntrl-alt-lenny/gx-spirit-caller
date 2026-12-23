typedef struct {
    char               _0[0xcb0];
    unsigned long long tick;
    char               _cb8[0x59];
    signed char        slot;
} game_0203e95c_t;

extern char data_020bed88[];
extern char data_020bed90[];
extern long long func_02092fc8(void);
extern void func_0203e384(int a0, int a1, int a2, int a3);

int func_0203e90c(game_0203e95c_t *g) {
    g->tick = func_02092fc8();
    g->slot = 0;
    g->tick = func_02092fc8();
    func_0203e384((int)data_020bed88, (int)data_020bed90, g->slot, 0x200000);
    return 3;
}
