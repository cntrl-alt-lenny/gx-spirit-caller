typedef unsigned int u32;

struct Card {
    u32 id : 13;
    u32 rest : 19;
};

struct Player {
    char pad0[0x14];
    u32 count;
    char pad18[0x400];
    struct Card cards[(0x868 - 0x418) / 4];
};

extern struct Player data_ov002_022cf08c[];
extern char data_ov002_022cf0a0[];
extern u32 func_0202b824(int id);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_022482c4(int player)
{
    u32 i = 0;

    if (*(u32 *)(data_ov002_022cf0a0 + (player & 1) * 0x868) <= i) {
        return;
    }
    do {
        if (func_0202b824(data_ov002_022cf08c[player & 1].cards[i].id) == 0x17) {
            func_ov002_02253370(player, 14, i);
        }
        i++;
    } while (i < data_ov002_022cf08c[player & 1].count);
}
