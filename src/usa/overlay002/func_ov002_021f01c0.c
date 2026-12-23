extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0c4[];
extern int func_0202e2a4(int id);
extern int func_ov002_021b8fc8(int a, int b);
extern int func_ov002_021bc7e8(int a, int b, int c);

struct Self {
    unsigned short f0;
    unsigned short side : 1;
};

struct Slot {
    unsigned id : 13;
};

int func_ov002_021f01c0(struct Self *self, int player, int idx) {
    int base = (player & 1) * 0x868;
    int off = idx * 20;
    if (func_0202e2a4(((struct Slot *)(data_ov002_022cf08c + base + 0x30 + off))->id) != 0)
        return 0;
    if (func_ov002_021b8fc8(player, idx) == 0)
        return 0;
    if (func_ov002_021bc7e8(self->side, player, idx) != 0) {
        if (self->side == player || *(unsigned short *)(data_ov002_022cf0c4 + base + off) != 0)
            return 1;
    }
    return 0;
}
