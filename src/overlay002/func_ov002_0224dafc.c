struct Card { unsigned id:13; unsigned rest:19; };
struct Player { char pad[0x10]; unsigned int count; char pad2[0x24c]; struct Card cards[386]; };
struct Count { unsigned int count; char pad[0x864]; };
extern struct Player data_ov002_022cf16c[];
extern struct Count data_ov002_022cf17c[];
extern int func_0202e234(int id);
extern int func_0203058c(int id);
extern void func_ov002_02253458(int player, int kind, int index);

void func_ov002_0224dafc(int player) {
    unsigned int i = 0;
    if (i < data_ov002_022cf17c[player & 1].count) {
        int kind = 0xd;
        do {
            int id = data_ov002_022cf16c[player & 1].cards[i].id;
            if (func_0202e234(id) && !func_0203058c(id))
                func_ov002_02253458(player, kind, i);
        } while (++i < data_ov002_022cf16c[player & 1].count);
    }
}
