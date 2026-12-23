typedef unsigned int u32;
typedef struct { u32 count; char rest[0x864]; } CountRow;
typedef struct { u32 id:13; u32 rest:19; } Card;
extern char data_ov002_022cf08c[];
extern CountRow data_ov002_022cf0a4[];
extern int func_020307b4(int id);
extern int func_02030b30(int a0);
extern int func_ov002_021ca310(int arg0, int arg1);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_022489c8(int player)
{
    u32 side = player & 1;
    u32 i = 0;
    if (data_ov002_022cf0a4[side].count > i) {
        Card *row;
        char *base = data_ov002_022cf08c + side * 0x868;
        row = (Card *)(base + 0x3a0);
        do {
            int id = row->id;
            if (func_020307b4(id) && func_02030b30(id) && func_ov002_021ca310(player, id))
                func_ov002_02253370(player, 12, i);
            i++;
            row++;
        } while (i < *(u32 *)(base + 0x18));
    }
}

