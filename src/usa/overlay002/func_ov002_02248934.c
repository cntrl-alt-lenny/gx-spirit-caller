typedef unsigned int u32;
typedef struct { u32 count; char rest[0x864]; } CountRow;
typedef struct { u32 id:13; u32 rest:19; } Card;
extern char data_ov002_022cf08c[];
extern CountRow data_ov002_022cf0a0[];
extern int func_0202df24(int a, int b);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_02248934(int player)
{
    u32 side = player & 1;
    u32 i = 0;
    if (data_ov002_022cf0a0[side].count > i) {
        Card *row;
        char *base = data_ov002_022cf08c + side * 0x868;
        row = (Card *)(base + 0x418);
        do {
            if (func_0202df24(row->id, 0x12e5))
                func_ov002_02253370(player, 14, i);
            i++;
            row++;
        } while (i < *(u32 *)(base + 0x14));
    }
}
