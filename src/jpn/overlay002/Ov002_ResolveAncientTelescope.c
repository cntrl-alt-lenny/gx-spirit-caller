struct Ov02169a0Self {
    unsigned short f_0;
    unsigned short b0 : 1;
};

extern int data_ov002_022cd664[];
extern char data_ov002_022cf09c[];
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);

int Ov002_ResolveAncientTelescope(struct Ov02169a0Self *self) {
    unsigned bit0 = self->b0;

    if (*(int *)(data_ov002_022cf09c + ((1 - bit0) & 1) * 0x868) == 0)
        goto ret0;
    if (data_ov002_022cd664[bit0] != 0)
        goto ret0;
    Ov002_OpenCardList(bit0, 5, self->f_0, 0);
ret0:
    return 0;
}
