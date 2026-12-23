typedef unsigned int u32;
typedef struct { u32 id : 13; u32 rest : 19; } Card;
typedef struct { u32 count; char rest[0x864]; } CountRow;

extern char data_ov002_022cf16c[];
extern CountRow data_ov002_022cf17c[];
extern int func_ov002_021ca3f0(int arg0, int arg1);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_022499b0(int player, int id)
{
    u32 i;
    u32 side;

    if (id == 0x15b6)
        id = 0x15b7;
    side = player & 1;
    i = 0;
    if (data_ov002_022cf17c[side].count > i) {
        Card *card;
        char *base = data_ov002_022cf16c + side * 0x868;
        card = (Card *)(base + 0x260);
        do {
            if (id == card->id && func_ov002_021ca3f0(player, id))
                func_ov002_02253458(player, 13, i);
            i++;
            card++;
        } while (i < *(u32 *)(base + 0x10));
    }
}
