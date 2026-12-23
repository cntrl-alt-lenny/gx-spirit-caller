struct Ctx { char pad[0xcec]; int w; };
extern struct Ctx data_ov002_022d016c;
extern int func_ov002_021baca8(int a0, int a1, int a2);
extern int func_ov002_021de480(int arg0, int arg1, int arg2, int arg3);
extern int func_ov002_022550b8(int player);

int func_ov002_02255148(void)
{
    int player;
    int j;
    int i;

    for (i = 0; i < 2; i++) {
        player = data_ov002_022d016c.w ^ i;
        for (j = 0; j <= 4; j++) {
            if (func_ov002_021baca8(player, j, 0x13a4) && func_ov002_022550b8(player)) {
                func_ov002_021de480(player, j, 0, 0);
                return 1;
            }
        }
    }
    return 0;
}
