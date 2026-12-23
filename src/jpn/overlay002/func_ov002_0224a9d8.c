struct Slot { unsigned id:13; unsigned a:2; unsigned state:2; unsigned rest:15; };
struct Player { char pad0[0x14]; unsigned int count; char pad18[0x400]; struct Slot cards[276]; };
struct Count { unsigned int count; char pad[0x864]; };
extern struct Player data_ov002_022cf08c[];
extern struct Count data_ov002_022cf0a0[];
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_0224a9d8(int player) {
    unsigned int i = 0;
    if (data_ov002_022cf0a0[player & 1].count > i) {
        do {
            if (data_ov002_022cf08c[player & 1].cards[i].state == 2)
                func_ov002_02253370(player, 14, i);
            i++;
        } while (i < data_ov002_022cf08c[player & 1].count);
    }
}
