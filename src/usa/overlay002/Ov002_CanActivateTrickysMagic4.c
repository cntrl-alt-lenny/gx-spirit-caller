typedef unsigned short u16;
struct S0220919c { u16 f0; u16 bit0:1; u16 idx:5; u16 rest:10; };
extern int Ov002_CountMonsters(int player);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CanSlotGoToGrave(int player, int index);
extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);
int Ov002_CanActivateTrickysMagic4(struct S0220919c *self) {
    if (!Ov002_CanSlotGoToGrave(self->bit0, self->idx)) return 0;
    if (!Ov002_CanSpecialSummon(self->bit0)) return 0;
    if (!Ov002_IsSummonTypeAndAttributeAllowed(self->bit0, 0x1815)) return 0;
    if (Ov002_CountMonsters(1 - self->bit0)) {
        int a = Ov002_CountMonsters(1 - self->bit0);
        int b = Ov002_CountFreeMonsterZones(self->bit0);
        return a <= b + 1;
    }
    return 0;
}
