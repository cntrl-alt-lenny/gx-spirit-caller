struct Card { unsigned int id:13; unsigned int rest:19; };
struct Player { char pad0[0x10]; unsigned int count; char pad14[0x24c]; struct Card cards[386]; };
struct CountRow { unsigned int count; char pad[0x864]; };
extern unsigned int func_0202b878(int id);
extern void func_ov002_02253458(int player, int kind, int idx);
extern struct Player data_ov002_022cf16c[];
extern struct CountRow data_ov002_022cf17c[];
void func_ov002_0224c034(int player)
{
    unsigned int i = 0;
    if (data_ov002_022cf17c[player & 1].count <= i) return;
    do {
        if (func_0202b878(data_ov002_022cf16c[player & 1].cards[i].id) == 0x17)
            func_ov002_02253458(player, 13, i);
        i++;
    } while (i < data_ov002_022cf16c[player & 1].count);
}
