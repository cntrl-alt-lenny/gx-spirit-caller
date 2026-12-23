typedef unsigned int u32;
typedef struct { u32 id:13; u32 rest:19; } Card;
struct Count { u32 n; char pad[0x864]; };
extern char data_ov002_022cf16c[];
extern struct Count data_ov002_022cf17c[];
extern u32 func_0202b8c0(int id);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224cd18(int player)
{
    u32 i = 0;
    Card *card;
    char *base;

    if (i >= data_ov002_022cf17c[player & 1].n) {
        return;
    }
    base = data_ov002_022cf16c + (player & 1) * 0x868;
    card = (Card *)(base + 0x260);
    do {
        if (func_0202b8c0(card->id) == 3) {
            func_ov002_02253458(player, 13, i);
        }
        i++;
        card++;
    } while (i < *(u32 *)(base + 0x10));
}
