struct Card { unsigned id:13; unsigned rest:19; };
struct Player { char pad0[0x14]; unsigned int count; char pad18[0x400]; struct Card cards[0x114]; };
struct Count { unsigned int count; char pad[0x864]; };
extern struct Player data_ov002_022cf16c[];
extern struct Count data_ov002_022cf180[];
extern int func_0202f9e8(int x);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224e230(int player) {
    int i = 0;
    if (i < data_ov002_022cf180[player & 1].count) {
        do {
            if (func_0202f9e8(data_ov002_022cf16c[player & 1].cards[i].id) == 1)
                func_ov002_02253458(player, 14, i);
            i++;
        } while (i < data_ov002_022cf16c[player & 1].count);
    }
}
