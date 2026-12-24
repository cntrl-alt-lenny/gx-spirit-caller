typedef unsigned int u32;
extern char data_ov002_022cf08c[];

struct Ov002287Self {
    unsigned short f_0;
    unsigned short f2_b0 : 1;
    unsigned short : 15;
    unsigned short f_4;
};

extern int func_ov002_021bc538(unsigned bit);
extern int func_ov002_021ca1d8(int a);
extern int func_ov002_021b98d4(unsigned bit, unsigned field9);
extern int func_ov002_021c3304(int bit, int bit2, int idx);
extern void func_ov002_0227acc8(int side, void *p, int c, int d);

int func_ov002_022286d4(struct Ov002287Self *self, int unused1) {
    int idx;
    char *ptr;

    if (!func_ov002_021bc538(self->f2_b0)) {
        return 0;
    }
    if (!func_ov002_021ca1d8(self->f2_b0)) {
        return 0;
    }
    idx = func_ov002_021b98d4(self->f2_b0, ((unsigned)(self->f_4 << 17)) >> 23);
    if (idx >= 0) {
        if (func_ov002_021c3304(self->f2_b0, self->f2_b0, idx)) {
            ptr = data_ov002_022cf08c + (self->f2_b0 & 1) * 0x868 + 0x418 + idx * 4;
            func_ov002_0227acc8(self->f2_b0, ptr, 1, self->f_0 << 16);
        }
    }
    return 0;
}
