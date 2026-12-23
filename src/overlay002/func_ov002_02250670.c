typedef unsigned int u32;
struct Card { u32 id : 13; u32 rest : 19; };
struct Player { char pad0[0x10]; u32 count; char pad14[0x260 - 0x14]; struct Card cards[(0x868 - 0x260) / 4]; };
struct Count { u32 count; char pad[0x864]; };
extern struct Player data_ov002_022cf16c[];
extern struct Count data_ov002_022cf17c[];
extern int func_0202effc(int id);
extern int func_ov002_021ca440(int player, int id);
extern void func_ov002_02253458(int player, int kind, int index);

void func_ov002_02250670(int player)
{
    u32 i = 0;
    if (data_ov002_022cf17c[player & 1].count <= i)
        return;
    do {
        int id = data_ov002_022cf16c[player & 1].cards[i].id;
        if (func_0202effc(id) && func_ov002_021ca440(player, id))
            func_ov002_02253458(player, 13, i);
        i++;
    } while (i < data_ov002_022cf16c[player & 1].count);
}
