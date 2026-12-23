struct Ov002Self;
struct Duel { char pad[0xcec]; int side; };
extern struct Duel data_ov002_022d008c;
extern int func_ov002_02257564(int arg0, int arg1, int arg2);
extern int func_ov002_021d6718(struct Ov002Self *self, int player, int idx, int arg3, int arg4);
int func_ov002_0221ae20(struct Ov002Self *self) {
    int side;
    for (int j, i = 0; i < 2; i++) {
        side = data_ov002_022d008c.side ^ i;
        for (j = 0; j < 5; j++) {
            if (func_ov002_02257564((int)self, side, j)) {
                func_ov002_021d6718(self, side, j, 0, 0);
            }
        }
    }
    return 0;
}
