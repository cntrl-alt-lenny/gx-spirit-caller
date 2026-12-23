struct Func02209e00F2 {
    unsigned short bit0 : 1;
    unsigned short field5 : 5;
    unsigned short rest : 10;
};

struct Func02209e00Self {
    unsigned short pad0;
    struct Func02209e00F2 f2;
};

extern int func_ov002_021ca1d8(int a);
extern int func_ov002_021bc7e8(unsigned int bit, unsigned int bit2, unsigned int field5);

int func_ov002_02209d10(struct Func02209e00Self *self) {
    if (func_ov002_021ca1d8(self->f2.bit0) == 0)
        return 0;
    return func_ov002_021bc7e8(self->f2.bit0, self->f2.bit0, self->f2.field5) != 0;
}
