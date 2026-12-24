struct Func022082c4F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};

struct Func022082c4Self {
    unsigned short pad0;
    struct Func022082c4F2 f2;
};

extern int Ov002_CanSpecialSummon(int a);
extern int func_ov002_021ff1d8(struct Func022082c4Self *self, int bit);
extern char data_ov002_022cf09c[];

int Ov002_CanActivateNinjitsuArtOfTransformation(struct Func022082c4Self *self) {
    if (Ov002_CanSpecialSummon(self->f2.bit0) != 0) {
        return (*(int *)(data_ov002_022cf09c + (self->f2.bit0 & 1) * 0x868)
                + func_ov002_021ff1d8(self, self->f2.bit0)) != 0;
    }
    return 0;
}
