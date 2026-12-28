struct S4a8 {
    unsigned short f0;
    unsigned short b0 : 1;
    unsigned short c : 5;
    unsigned short pad : 8;
    unsigned short b14 : 1;
    unsigned short pad2 : 1;
};

extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov002_CountInGrave(int side, unsigned int id);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_CountFreeMonsterZonesFor(const void *unusedEffect, int player);

int Ov002_CanActivateValkyrionTheMagnaWarrior(struct S4a8 *self) {
    int id = self->b0 ^ self->b14;

    if (Ov002_CanTribute(id, self->b0, self->c) == 0) return 0;
    if (Ov002_CountFreeMonsterZonesFor(self, id) < (id != self->b0) + 2) return 0;
    if (Ov002_CanSpecialSummon(id) == 0) return 0;
    if (Ov002_CountInGrave(id, 0x1288) == 0) return 0;
    if (Ov002_CountInGrave(id, 0x129b) == 0) return 0;
    if (Ov002_CountInGrave(id, 0x12b8) == 0) return 0;
    return 2;
}
