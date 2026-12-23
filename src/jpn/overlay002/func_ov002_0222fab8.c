struct Slot { unsigned int id:13; unsigned int player:1; unsigned int rest:18; unsigned int other[4]; };
struct State { int pad; int player; int pad2[6]; int idx; };
struct Self { unsigned short x; unsigned short player:1; unsigned short rest:15; };
extern struct State data_ov002_022cd314;
extern int data_ov002_022cd664[];
extern unsigned char data_ov002_022ce1a8[];
extern unsigned char data_ov002_022cf08c[];
extern unsigned char data_ov002_022d008c[];
extern int func_ov002_021ae3a4(int x);
extern int func_ov002_021de3c0(int arg0, int arg1, int arg2);
extern int func_ov002_021de438(int self, int player, int idx);
int func_ov002_0222fab8(int self) {
    switch (*(int *)(data_ov002_022ce1a8 + 0x5a8)) {
    case 0x80: {
        struct Slot *slot = (struct Slot *)(data_ov002_022cf08c + (data_ov002_022cd314.player & 1) * 0x868 + 0x30);
        slot += data_ov002_022cd314.idx;
        if (slot->id == 0) return 0;
        if (data_ov002_022cd314.player != slot->player) {
            *(int *)(data_ov002_022d008c + 0xd44) = 0;
        } else if (data_ov002_022cd664[((struct Self *)self)->player] == 1) {
            *(int *)(data_ov002_022d008c + 0xd44) = 1;
        } else {
            func_ov002_021ae3a4(0x137);
        }
        return 0x7f;
    }
    case 0x7f:
        if (*(int *)(data_ov002_022d008c + 0xd44)) {
            func_ov002_021de438(self, data_ov002_022cd314.player, data_ov002_022cd314.idx);
        } else {
            func_ov002_021de3c0(self, data_ov002_022cd314.player, data_ov002_022cd314.idx);
        }
        break;
    }
    return 0;
}
