struct Card { unsigned int id : 13; unsigned int rest : 19; };
struct Player {
    char pad0[0x10];
    unsigned int count;
    char pad14[0x260 - 0x14];
    struct Card cards[(0x868 - 0x260) / 4];
};
struct Count { unsigned int count; char pad[0x864]; };

extern struct Player data_ov002_022cf16c[];
extern struct Count data_ov002_022cf17c[];
extern unsigned int func_0202b878(int id);
extern unsigned int func_0202b8c0(int id);
extern int func_ov002_02253458(int a, int b, int c);

void func_ov002_02249a54(int player) {
    unsigned int i = 0;
    if (data_ov002_022cf17c[player & 1].count <= i)
        return;
    do {
        if (func_0202b878(data_ov002_022cf16c[player & 1].cards[i].id) == 0x16 &&
            func_0202b8c0(data_ov002_022cf16c[player & 1].cards[i].id) == 6)
            func_ov002_02253458(player, 0xd, i);
        i++;
    } while (i < data_ov002_022cf16c[player & 1].count);
}
