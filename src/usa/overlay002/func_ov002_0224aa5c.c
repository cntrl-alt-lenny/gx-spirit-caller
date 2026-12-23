struct Slot { unsigned id:13; unsigned rest:19; };
struct Player {
    char pad0[0x14];
    unsigned int count;
    char pad18[0x400];
    struct Slot slots[(0x868 - 0x418) / 4];
};
extern struct Player data_ov002_022cf08c[];
extern char data_ov002_022cf0a0[];
extern int func_0202e1e0(int x);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_0224aa5c(int player) {
    unsigned int idx = 0;
    if (*(unsigned int *)(data_ov002_022cf0a0 + (player & 1) * 0x868) <= idx) return;
    do {
        if (func_0202e1e0(data_ov002_022cf08c[player & 1].slots[idx].id) != 0) {
            func_ov002_02253370(player, 14, idx);
        }
        idx++;
    } while (idx < data_ov002_022cf08c[player & 1].count);
}
