struct Card { unsigned int id : 13; unsigned int rest : 19; };
struct Player {
    char pad0[0x14];
    unsigned int count;
    char pad18[0x400];
    struct Card cards[0x114];
};
struct Count { unsigned int value; char pad[0x864]; };
extern struct Player data_ov002_022cf08c[];
extern struct Count data_ov002_022cf0a0[];
extern int func_0202e274(int unused0);
extern int func_ov002_021c3304(int a, int b, int c);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_0224ef3c(int player) {
    int i;
    i = 0;
    if (data_ov002_022cf0a0[player & 1].value <= i) return;
    do {
        if (func_0202e274(data_ov002_022cf08c[player & 1].cards[i].id) != 0 &&
            func_ov002_021c3304(player, player, i) != 0) {
            func_ov002_02253370(player, 14, i);
        }
        i++;
    } while (i < data_ov002_022cf08c[player & 1].count);
}
