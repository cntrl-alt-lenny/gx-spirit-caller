extern int DwcAp_GetState(void);
extern void *DwcAp_GetWorkBlock(int sel);
extern int func_0203d838(void *);
extern int func_0203d974(void *);

int func_0203da90(void) {
    int v = DwcAp_GetState();
    void *game;

    game = DwcAp_GetWorkBlock(0x10);
    switch (v) {
        case 7:
            v = func_0203d974(game);
            break;
        case 8:
            v = func_0203d838(game);
            break;
    }
    return v;
}
