typedef struct {
    unsigned short f0;
    unsigned short flag0 : 1;
    unsigned short field : 5;
    unsigned short : 10;
} Card021c1e44;
struct Slot { unsigned int id : 13; };
extern int func_ov002_021c1d64(Card021c1e44 *a0, int a1, int a2);
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0c4[];
extern char data_ov002_022cf0c2[];
int func_ov002_021f1368(Card021c1e44 *self, int player, int idx) {
    if (idx >= 5) return 0;
    if (((struct Slot *)(data_ov002_022cf08c + (player & 1) * 0x868 + 0x30 + idx * 20))->id == 0) return 0;
    if (player != self->flag0) return 0;
    if (*(unsigned short *)(data_ov002_022cf0c4 + (player & 1) * 0x868 + idx * 20) != 0) return 0;
    if (*(unsigned short *)(data_ov002_022cf0c2 + (player & 1) * 0x868 + idx * 20) == 0) return 0;
    return func_ov002_021c1d64(self, player, idx) == 0;
}

