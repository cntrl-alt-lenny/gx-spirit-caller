typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { u32 id:13; u32 flag:1; u32 pad:8; u32 tag:8; u32 rest:2; } Card;
extern char data_ov002_022cf16c[];
typedef struct { char pad[0xd60]; int key; int pad2[2]; int player; int owner; } State;
extern State data_ov002_022d016c;
extern char data_ov002_022cd524[];
extern int func_ov002_021bca00(int self, int id, int player, int slot);
extern int func_ov002_021c9e14(int arg0);
extern int func_ov002_02271a78(int arg0, int arg1, int arg2);
extern void func_ov002_0227ab9c(int a, int b);
extern int func_ov002_0227d6f8(int a, int card, int mode, int count, unsigned short *list);
extern int func_ov002_0227d8c4(int player, int slot, int flag);
extern int func_ov002_02298a98(int player, int index);

int func_ov002_02298dcc(int player, int index, int flag) {
    int offset = (player & 1) * 0x868;
    Card *cards = (Card *)(offset + (u32)data_ov002_022cf16c + 0x120);
    u16 list[4];
    int id, n, r, i, slot;
    id = cards[index].id;
    n = func_ov002_0227d8c4(player, cards[index].tag * 2 + cards[index].flag, flag);
    if (func_ov002_021c9e14(player) == 0) flag = 1;
    i = 0;
    while (i < n) {
        r = func_ov002_0227d6f8(player, id, 0, i, list);
        if (r == -1) return -1;
        if (player == (unsigned char)r) {
            slot = ((u16)r >> 8) & 0xff;
            if (func_ov002_02298a98(player, slot) != 0) {
                func_ov002_0227ab9c(player, slot);
                return 0;
            }
        }
        if (func_ov002_021bca00(player, id, (unsigned char)r, ((u16)r >> 8) & 0xff) != 0) {
            list[i++] = r;
        }
        list[i++] = r;
    }
    data_ov002_022d016c.player = player;
    data_ov002_022d016c.owner = player;
    data_ov002_022d016c.key = cards[index].tag * 2 + cards[index].flag;
    func_ov002_02271a78(flag == 0, 0, 1);
    *(int *)(data_ov002_022cd524 + 0x1cc) = 0;
    return 1;
}
