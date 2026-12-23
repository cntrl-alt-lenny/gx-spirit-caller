struct Slot { unsigned id:13; unsigned rest:19; };
struct Player {
    char pad0[0x14];
    unsigned int count;
    char pad18[0x400];
    struct Slot slots[(0x868 - 0x418) / 4];
};
extern struct Player data_ov002_022cf16c[];
extern char data_ov002_022cf180[];
extern int func_0202e234(int x);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224ab44(int player) {
    unsigned int idx = 0;
    if (*(unsigned int *)(data_ov002_022cf180 + (player & 1) * 0x868) <= idx) return;
    do {
        if (func_0202e234(data_ov002_022cf16c[player & 1].slots[idx].id) != 0) {
            func_ov002_02253458(player, 14, idx);
        }
        idx++;
    } while (idx < data_ov002_022cf16c[player & 1].count);
}
