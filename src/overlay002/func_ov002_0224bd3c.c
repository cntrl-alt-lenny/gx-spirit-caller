struct Card { unsigned int id : 13; unsigned int f13 : 1; unsigned int pad14 : 8; unsigned int f22 : 8; unsigned int rest : 2; };
struct Player {
    char pad0[0x120];
    struct Card cards[(0x868 - 0x120) / 4];
};

extern struct Player data_ov002_022cf16c[];
extern int func_ov002_021b9128(int a, int b);
extern int func_ov002_021c38c4(int side, int index);
extern int func_ov002_021ca440(int arg0, int arg1);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224bd3c(int player, int unused, int idx) {
    int id = data_ov002_022cf16c[player & 1].cards[idx].id;
    if (func_ov002_021b9128(id, 2) == 0)
        return;
    if (func_ov002_021c38c4(player, data_ov002_022cf16c[player & 1].cards[idx].f22 * 2 + data_ov002_022cf16c[player & 1].cards[idx].f13) > 4)
        return;
    if (func_ov002_021ca440(player, id) == 0)
        return;
    func_ov002_02253458(player, 0xb, idx);
}
