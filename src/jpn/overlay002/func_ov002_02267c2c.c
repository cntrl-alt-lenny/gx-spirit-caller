extern int func_ov002_021babc8(int player, int idx, int arg1);
extern int func_ov002_021de390(int a, int b, int c, int d);
extern int data_ov002_022cf098[];

int func_ov002_02267c2c(int player) {
    int i;
    if (*(unsigned int *)((char *)data_ov002_022cf098 + (player & 1) * 0x868) <= 4) {
        for (i = 5; i < 10; i++) {
            if (func_ov002_021babc8(player, i, 0x1540) != 0) {
                func_ov002_021de390(player, i, 0, 0);
                return 0;
            }
        }
    }
    return 1;
}
