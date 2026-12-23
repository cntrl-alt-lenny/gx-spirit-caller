extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0c4[];
extern int func_ov002_021c1fa4(void *self, int player, int idx, int flag);
extern int func_ov002_021c8390(int player, int idx);

typedef struct {
    unsigned short pad0;
    unsigned short side : 1;
    unsigned short rest : 15;
    unsigned short pad2[4];
    unsigned short limit;
} Obj;

typedef struct {
    unsigned int val : 13;
    unsigned int rest : 19;
} Bits;

int func_ov002_021f05dc(Obj *self, int player, int idx) {
    if (idx >= 5)
        return 0;
    if (player == self->side)
        return 0;
    if (((Bits *)(data_ov002_022cf08c + (player & 1) * 0x868 + 0x30 + idx * 0x14))->val == 0)
        return 0;
    if (*(unsigned short *)(data_ov002_022cf0c4 + (player & 1) * 0x868 + idx * 0x14) == 0)
        return 0;
    if (func_ov002_021c1fa4(self, player, idx, 1) == 0)
        return 0;
    return func_ov002_021c8390(player, idx) <= self->limit;
}
