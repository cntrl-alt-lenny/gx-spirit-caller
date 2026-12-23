typedef struct {
    unsigned int id : 13;
    unsigned int rest : 19;
} Card;

typedef struct {
    char pad0[0x10];
    unsigned int count;
    char pad14[0x260 - 0x14];
    Card cards[(0x868 - 0x260) / 4];
} Player;

typedef struct {
    unsigned int count;
    char pad[0x868 - 4];
} Count;

extern Player data_ov002_022cf08c[];
extern Count data_ov002_022cf09c[];
extern int func_0202e1e0(int x);
extern int func_0202b854(int id);
extern unsigned int func_0202b824(int id);
extern void func_ov002_02253370(int player, int a, int b);

void func_ov002_0224afc8(int player)
{
    unsigned int i;

    i = 0;
    if (data_ov002_022cf09c[player & 1].count > i) {
        do {
            int id = data_ov002_022cf08c[player & 1].cards[i].id;
            if (func_0202e1e0(id) && func_0202b854(id) <= 4 && func_0202b824(id) == 0xf)
                func_ov002_02253370(player, 0xd, i);
            i++;
        } while (i < data_ov002_022cf08c[player & 1].count);
    }
}
