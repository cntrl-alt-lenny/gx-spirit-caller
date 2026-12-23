struct Ctx { char pad[0xcec]; int w; };
extern struct Ctx data_ov002_022d008c;
extern int func_ov002_021babc8(int a0, int a1, int a2);
extern int func_ov002_021de390(int arg0, int arg1, int arg2, int arg3);
extern int func_ov002_02254fd0(int player);

int func_ov002_02255060(void)
{
    int player;
    int j;
    int i;

    for (i = 0; i < 2; i++) {
        player = data_ov002_022d008c.w ^ i;
        for (j = 0; j <= 4; j++) {
            if (func_ov002_021babc8(player, j, 0x13a4) && func_ov002_02254fd0(player)) {
                func_ov002_021de390(player, j, 0, 0);
                return 1;
            }
        }
    }
    return 0;
}
