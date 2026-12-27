extern int DwcAp_GetState(void);
extern void *DwcAp_GetWorkBlock(int sel);
extern int func_0203d888(void *);
extern int func_0203d9c4(void *);

int func_0203dae0(void) {
    int v = DwcAp_GetState();
    void *game;

    game = DwcAp_GetWorkBlock(0x10);
    switch (v) {
        case 7:
            v = func_0203d9c4(game);
            break;
        case 8:
            v = func_0203d888(game);
            break;
    }
    return v;
}
