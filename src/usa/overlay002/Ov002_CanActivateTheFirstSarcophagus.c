typedef unsigned short u16;
struct S02208798 { u16 f0; u16 bit0:1; u16 b1_5:5; u16 b6_11:6; u16 b12_15:4; };
extern int Ov002_CountFreeSpellZones(int player);
int Ov002_CanActivateTheFirstSarcophagus(struct S02208798 *self) {
    if (self->b6_11 == 5) return Ov002_CountFreeSpellZones(self->bit0) > 0;
    return 1;
}
