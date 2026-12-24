struct Func022000e4F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};

struct Func022000e4Self {
    unsigned short pad0;
    struct Func022000e4F2 f2;
};

extern int Ov002_CanSpecialSummon(int a);
extern char data_ov002_022cf098[];

int func_ov002_021ffff4(struct Func022000e4Self *self, int unused1) {
    if (Ov002_CanSpecialSummon(self->f2.bit0) == 0)
        return 0;
    return *(int *)(data_ov002_022cf098 + (self->f2.bit0 & 1) * 0x868) != 0;
}
