struct Card { unsigned id:13; unsigned rest:19; };
struct Player {
    char pad0[0x14];
    unsigned int count;
    char pad18[0x400];
    struct Card cards[(0x868 - 0x418) / 4];
};
extern struct Player data_ov002_022cf16c[];
extern char data_ov002_022cf180[];
extern unsigned int func_0202b8c0(int id);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224cc90(int player) {
    unsigned int i = 0;

    if (i < *(unsigned int *)(data_ov002_022cf180 + (player & 1) * 0x868)) {
        do {
            if (func_0202b8c0(data_ov002_022cf16c[player & 1].cards[i].id) == 3) {
                func_ov002_02253458(player, 14, i);
            }
            i++;
        } while (i < data_ov002_022cf16c[player & 1].count);
    }
}
