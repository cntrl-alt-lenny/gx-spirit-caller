struct Card { unsigned int id : 13; unsigned int f13 : 1; unsigned int pad14 : 8; unsigned int f22 : 8; unsigned int rest : 2; };
struct Player {
    char pad0[0x120];
    struct Card cards[(0x868 - 0x120) / 4];
};

extern struct Player data_ov002_022cf08c[];
extern int func_ov002_021b9048(int a, int b);
extern int func_ov002_021c37e4(int side, int index);
extern int func_ov002_021ca360(int arg0, int arg1);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_0224bc54(int player, int unused, int idx) {
    int id = data_ov002_022cf08c[player & 1].cards[idx].id;
    if (func_ov002_021b9048(id, 2) == 0)
        return;
    if (func_ov002_021c37e4(player, data_ov002_022cf08c[player & 1].cards[idx].f22 * 2 + data_ov002_022cf08c[player & 1].cards[idx].f13) > 4)
        return;
    if (func_ov002_021ca360(player, id) == 0)
        return;
    func_ov002_02253370(player, 0xb, idx);
}
