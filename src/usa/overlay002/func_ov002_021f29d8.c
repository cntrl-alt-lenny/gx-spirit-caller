typedef struct {
    unsigned int val : 13;
    unsigned int rest : 19;
} Bits;

typedef struct {
    unsigned short pad0;
    unsigned short side : 1;
    unsigned short rest : 15;
} Hdr;

extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0c4[];
extern char data_ov002_022cf0c2[];
extern int func_ov002_021c1e10(Hdr *self, int player, int idx);
extern int func_ov002_021c1d64(void *self, int player, int idx);
extern int func_ov002_021c1fa4(void *self, int player, int idx, int z);

int func_ov002_021f29d8(Hdr *self, int player, int idx) {
    int off;
    int o2;
    if (idx >= 5)
        return 0;
    if (player == self->side)
        return 0;
    off = (player & 1) * 0x868;
    o2 = idx * 0x14;
    if (((Bits *)(data_ov002_022cf08c + off + 0x30 + o2))->val == 0)
        return 0;
    if (*(unsigned short *)(data_ov002_022cf0c4 + off + o2) == 0)
        return 0;
    if (*(unsigned short *)(data_ov002_022cf0c2 + off + o2) != 0)
        return 0;
    if (func_ov002_021c1e10(self, player, idx) == 0)
        return 0;
    if (func_ov002_021c1d64(self, player, idx) != 0)
        return 0;
    return func_ov002_021c1fa4(self, player, idx, 1) != 0;
}
