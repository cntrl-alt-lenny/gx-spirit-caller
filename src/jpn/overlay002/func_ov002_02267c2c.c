extern int Ov002_IsCardActiveAt(int player, int idx, int arg1);
extern int Ov002_DestroySlotByCardId(int a, int b, int c, int d);
extern int data_ov002_022cf098[];

int func_ov002_02267c2c(int player) {
    int i;
    if (*(unsigned int *)((char *)data_ov002_022cf098 + (player & 1) * 0x868) <= 4) {
        for (i = 5; i < 10; i++) {
            if (Ov002_IsCardActiveAt(player, i, 0x1540) != 0) {
                Ov002_DestroySlotByCardId(player, i, 0, 0);
                return 0;
            }
        }
    }
    return 1;
}
