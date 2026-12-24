extern int data_ov002_022d008c[];
extern int func_ov002_02257564(int arg0, int arg1, int arg2);
extern void func_ov002_021d92f0(int a, int b, int c);

int Ov002_ResolveEternalDread(int arg0) {
    int player;
    int i;
    for (i = 0; i < 2; i++) {
        player = data_ov002_022d008c[0xcec / 4] ^ i;
        if (func_ov002_02257564(arg0, player, 10)) {
            func_ov002_021d92f0(player, 10, 2);
        }
    }
    return 0;
}
