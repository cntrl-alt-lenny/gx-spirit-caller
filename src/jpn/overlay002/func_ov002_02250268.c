struct Card { unsigned int id : 13; unsigned int rest : 19; };
struct Player { char pad0[0x14]; unsigned int count; char pad18[0x400]; struct Card cards[276]; };
struct Count { unsigned int count; char pad[0x864]; };
extern struct Player data_ov002_022cf08c[];
extern struct Count data_ov002_022cf0a0[];
extern unsigned int func_0202b824(int id);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_02250268(int player) {
    unsigned int i = 0;
    if (data_ov002_022cf0a0[player & 1].count > i) {
        do {
            if (func_0202b824(data_ov002_022cf08c[player & 1].cards[i].id) == 0xf)
                func_ov002_02253370(player, 14, i);
            i++;
        } while (i < data_ov002_022cf08c[player & 1].count);
    }
}
