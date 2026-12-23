typedef unsigned int u32;
typedef struct { u32 id:13; u32 side:1; u32 pad:8; u32 index:8; u32 rest:2; } Card;
extern unsigned char data_ov002_022cf08c[];
extern void func_ov002_02254944(int a);
extern int func_ov002_021baf88(int id);
extern int func_0202e274(int unused0);
extern unsigned int func_0202b824(int id);
extern void func_ov002_021d721c(int player, Card *card, int flags, int kind, int active, int mode);
extern void func_ov002_021e267c(int player, int a, int b, int c);
void func_ov002_021d7974(int player, int index, int flag) {
    int kind = 14;
    Card *cards;
    func_ov002_02254944(player);
    if (flag != 0 && func_ov002_021baf88(0x19da) != 0) {
        if (func_0202e274(((Card *)(data_ov002_022cf08c + (player & 1) * 0x868 + 0x120))[index].id) != 0)
            kind = 12;
        else
            kind = 13;
    }
    cards = (Card *)(data_ov002_022cf08c + (player & 1) * 0x868 + 0x120);
    func_ov002_021d721c(player, &cards[index], 0x1000, kind, 0, 0);
    if (func_0202b824(cards[index].id) == 1)
        func_ov002_021e267c(player, 0x14e2, 2, 0);
}
