struct Card { unsigned id:13; unsigned rest:19; };
struct Player { char pad[0x10]; unsigned int count; char pad2[0x24c]; struct Card cards[386]; };
struct Count { unsigned int count; char pad[0x864]; };
extern struct Player data_ov002_022cf08c[];
extern struct Count data_ov002_022cf09c[];
extern int func_0202e1e0(int id);
extern int func_02030538(int id);
extern void func_ov002_02253370(int player, int kind, int index);

void func_ov002_0224da14(int player) {
    unsigned int i = 0;
    if (i < data_ov002_022cf09c[player & 1].count) {
        do {
            int id = data_ov002_022cf08c[player & 1].cards[i].id;
            if (func_0202e1e0(id) && !func_02030538(id))
                func_ov002_02253370(player, 0xd, i);
        } while (++i < data_ov002_022cf08c[player & 1].count);
    }
}
