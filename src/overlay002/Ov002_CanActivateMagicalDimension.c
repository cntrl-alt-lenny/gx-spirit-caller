struct S02206bf8 {
    unsigned short id;
    unsigned short b0 : 1;
    unsigned short _r : 15;
};

extern char data_ov002_022cf16c[];
extern char data_ov002_022cf178[];
extern int Ov002_CountFaceUpMonstersOfType(int player, int attr);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_CountListableCards(int player, int card, int filter);

int Ov002_CanActivateMagicalDimension(struct S02206bf8 *self) {
    unsigned int i;
    if (!Ov002_CountFaceUpMonstersOfType(self->b0, 0x12)) return 0;
    if (!Ov002_CanSpecialSummon(self->b0)) return 0;
    i = 0;
    if (*(unsigned int *)(data_ov002_022cf178 + (self->b0 & 1) * 0x868) > i) {
        do {
            if (Ov002_CountListableCards(self->b0, self->id, i)) return 1;
            i++;
        } while (i < *(unsigned int *)(data_ov002_022cf16c + (self->b0 & 1) * 0x868 + 0xc));
    }
    return 0;
}
