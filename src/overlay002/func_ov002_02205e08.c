struct Self {
    unsigned short id;
    unsigned short player : 1;
    unsigned short slot : 5;
    unsigned short rest : 8;
    unsigned short flip : 1;
    unsigned short last : 1;
};
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_SlotHasEffect(int arg0, int arg1, int arg2);
extern int Ov002_CanTribute(int a, int b, int c);
extern int Ov002_CountFreeMonsterZonesFor(int unused_a, int b);
extern int Ov002_IsZoneUsable(int a, int b);
extern int func_ov002_0223f6c4(struct Self *self);
extern int Ov002_CountListableCards(void *self, int arg1, int arg2);
extern int data_ov002_022cf17c[];

int func_ov002_02205e08(struct Self *self, int unused1) {
    int other = self->player ^ self->flip;
    if (Ov002_CanSpecialSummon(other) == 0) return 0;
    if (*(int *)((char *)data_ov002_022cf17c + (self->player & 1) * 0x868) == 0) {
        int value = func_ov002_0223f6c4(self);
        if (Ov002_CountListableCards((void *)self->player, self->id, value) == 0) return 0;
    }
    if (Ov002_SlotHasEffect(self->player, 11, 0xfa7) != 0) return 0;
    if (Ov002_CanTribute(other, self->player, self->slot) == 0) return 0;
    if (Ov002_CountFreeMonsterZonesFor((int)self, other) != 0 ||
        (other == self->player && Ov002_IsZoneUsable(self->player, self->slot) != 0)) return 1;
    return 0;
}


