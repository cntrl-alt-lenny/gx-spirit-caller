struct Self {
    unsigned short f0;
    struct {
        unsigned short bit0 : 1;
        unsigned short rest : 15;
    } f2;
};

extern char data_ov002_022cf288[];
extern int Ov002_CountMonsters(int bit0);
extern int Ov002_CountInHand(int bit0, unsigned short f0);
extern int Ov002_CountInHandAtOrAboveLevel(unsigned int bit0, unsigned int k);
extern int func_ov002_02280980(int bit0);

/* Ov002_AiUsesFiendsSanctuary: if Ov002_CountMonsters(bit0)>=2, gate
 * Ov002_CountInHand(bit0, 0x19a5) -> return 1 on success. Else, if bit17
 * of data_ov002_022cf288[bit0] is clear, gate Ov002_CountInHandAtOrAboveLevel(bit0,5) ->
 * return 1 on success. Finally return func_ov002_02280980(bit0) < 0. */
int Ov002_AiUsesFiendsSanctuary(struct Self *self) {
    if (Ov002_CountMonsters(self->f2.bit0) >= 2) {
        if (Ov002_CountInHand(self->f2.bit0, 0x19a5) != 0)
            return 1;
    }

    int flags = *(int *)(data_ov002_022cf288 + (self->f2.bit0 & 1) * 0x868);
    if ((((unsigned int)flags >> 17) & 1) == 0) {
        if (Ov002_CountInHandAtOrAboveLevel(self->f2.bit0, 5) != 0)
            return 1;
    }

    return func_ov002_02280980(self->f2.bit0) < 0;
}
