typedef struct {
    unsigned int val : 13;
    unsigned int rest : 19;
} Bits;

extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0c4[];
extern char data_ov002_022cf0cc[];
extern int func_0202b824(int id);
extern int func_ov002_021c1d64(void *self, int player, int idx);
extern int func_ov002_021c1fa4(void *self, int player, int idx, int z);

int func_ov002_021f2acc(void *self, int player, int idx) {
    int off = (player & 1) * 0x868;
    int o2 = idx * 0x14;
    unsigned int id = ((Bits *)(data_ov002_022cf08c + off + 0x30 + o2))->val;
    if (id == 0)
        return 0;
    if (*(unsigned short *)(data_ov002_022cf0c4 + off + o2) == 0)
        return 0;
    if (idx < 5 || idx > 10)
        return 0;
    if (((*(unsigned int *)(data_ov002_022cf0cc + off + o2) >> 9) & 1) == 0) {
        if (func_0202b824(id) == 0x17)
            return 0;
    }
    if (func_ov002_021c1fa4(self, player, idx, 0) == 0)
        return 0;
    return func_ov002_021c1d64(self, player, idx) == 0;
}
