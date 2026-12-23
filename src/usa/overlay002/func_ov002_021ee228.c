typedef struct {
    unsigned short f0;
    unsigned short flag0 : 1;
    unsigned short field : 5;
    unsigned short : 10;
} Card021c1e44;
struct Slot { unsigned int id : 13; };
extern char data_ov002_022cf08c[];
extern int data_ov002_022cd314[];
extern int func_ov002_021c1e10(Card021c1e44 *a0, int a1, int a2);
extern int func_ov002_021c1d64(Card021c1e44 *a0, int a1, int a2);
extern void func_ov002_021c4bbc(int player, int idx, int *out);
int func_ov002_021ee228(Card021c1e44 *self, int player, int idx) {
    int info[11];
    int value;
    if (idx >= 5) return 0;
    if (((struct Slot *)(data_ov002_022cf08c + (player & 1) * 0x868 + idx * 0x14 + 0x30))->id == 0) return 0;
    if (player == self->flag0) return 0;
    if (!((data_ov002_022cd314[0] == player && data_ov002_022cd314[7] == idx) ||
          (data_ov002_022cd314[1] == player && data_ov002_022cd314[8] == idx))) return 0;
    if (func_ov002_021c1e10(self, player, idx) == 0) return 0;
    if (func_ov002_021c1d64(self, player, idx) != 0) return 0;
    func_ov002_021c4bbc(player, idx, info);
    value = info[5] > info[6] ? info[5] : info[6];
    if (value / 100 == 0) return 0;
    return 1;
}

