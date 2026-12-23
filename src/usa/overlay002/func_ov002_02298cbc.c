typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { u32 id:13; u32 flag:1; u32 pad:8; u32 tag:8; u32 rest:2; } Card;
extern char data_ov002_022cf08c[];
typedef struct { char pad[0xd60]; int key; int pad2[2]; int player; int owner; } State;
extern State data_ov002_022d008c;
extern char data_ov002_022cd444[];
extern int func_ov002_021bc920(int self, int id, int player, int slot);
extern int func_ov002_021c9d34(int arg0);
extern int func_ov002_02271988(int arg0, int arg1, int arg2);
extern void func_ov002_0227aaac(int a, int b);
extern int func_ov002_0227d608(int a, int card, int mode, int count, unsigned short *list);
extern int func_ov002_0227d7d4(int player, int slot, int flag);
extern int func_ov002_02298988(int player, int index);

int func_ov002_02298cbc(int player, int index, int flag) {
    int offset = (player & 1) * 0x868;
    Card *cards = (Card *)(offset + (u32)data_ov002_022cf08c + 0x120);
    u16 list[4];
    int id, n, r, i, slot;
    id = cards[index].id;
    n = func_ov002_0227d7d4(player, cards[index].tag * 2 + cards[index].flag, flag);
    if (func_ov002_021c9d34(player) == 0) flag = 1;
    i = 0;
    while (i < n) {
        r = func_ov002_0227d608(player, id, 0, i, list);
        if (r == -1) return -1;
        if (player == (unsigned char)r) {
            slot = ((u16)r >> 8) & 0xff;
            if (func_ov002_02298988(player, slot) != 0) {
                func_ov002_0227aaac(player, slot);
                return 0;
            }
        }
        if (func_ov002_021bc920(player, id, (unsigned char)r, ((u16)r >> 8) & 0xff) != 0) {
            list[i++] = r;
        }
        list[i++] = r;
    }
    data_ov002_022d008c.player = player;
    data_ov002_022d008c.owner = player;
    data_ov002_022d008c.key = cards[index].tag * 2 + cards[index].flag;
    func_ov002_02271988(flag == 0, 0, 1);
    *(int *)(data_ov002_022cd444 + 0x1cc) = 0;
    return 1;
}
