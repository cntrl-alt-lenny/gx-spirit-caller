typedef struct {
    unsigned short w0;
    unsigned short bit0:1;
    unsigned short pad1:5;
    unsigned short kind:6;
    unsigned short pad12:2;
    unsigned short bit14:1;
    unsigned short pad15:1;
} S021ff3bc;
struct Self {
    S021ff3bc head;
    char pad4[0x10];
    unsigned int pad20:9;
    unsigned int bit9:1;
    unsigned int rest20:22;
};
extern int Ov002_CanActivateSpecialSummonWithFreeZone(S021ff3bc *effect, int unused1);
extern int Ov002_CountListableCards(int player, int card, int filter);
extern char data_ov002_022cf178[];
extern char data_ov002_022cf16c[];
int Ov002_CanActivateHiddenSoldiers(struct Self *self, int arg1) {
    unsigned int i;
    if ((unsigned short)(self->head.kind + 0xfffa) <= 1) {
        if (self->bit9 == self->head.bit0) return 0;
        if (Ov002_CanActivateSpecialSummonWithFreeZone(&self->head, arg1) == 0) return 0;
        i = 0;
        if (i < *(unsigned int *)(data_ov002_022cf178 + (self->head.bit0 & 1) * 0x868)) {
            do {
                if (Ov002_CountListableCards(self->head.bit0, self->head.w0, i) != 0) return 1;
                i++;
            } while (i < *(unsigned int *)(data_ov002_022cf16c + (self->head.bit0 & 1) * 0x868 + 0xc));
        }
    }
    return 0;
}

