/* Ov002_CanActivateSendSelfForThreeInGrave: 0x100-band Ov002_CanSpecialSummon predicate — require 021c22cc, a
 * Ov002_CountFreeMonsterZonesFor count over a Ov002_IsZoneUsable-dependent threshold,
 * Ov002_CanSpecialSummon, two Ov002_CountInGrave
 * queries clear, and a third set -> 2. */

struct Func0220a5b8F2 {
    unsigned short bit0 : 1;
    unsigned short field5 : 5;
    unsigned short rest : 10;
};

struct Func0220a5b8Self {
    unsigned short pad0;
    struct Func0220a5b8F2 f2;
};

extern int func_ov002_021c22cc(unsigned int player, unsigned int index);
extern int Ov002_CountFreeMonsterZonesFor(struct Func0220a5b8Self *self, unsigned int bit);
extern int Ov002_IsZoneUsable(unsigned int side, unsigned int slot);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_CountInGrave(unsigned int side, int id);

int Ov002_CanActivateSendSelfForThreeInGrave(struct Func0220a5b8Self *self) {
    int n, m;
    if (func_ov002_021c22cc(self->f2.bit0, self->f2.field5) == 0)
        return 0;
    n = Ov002_CountFreeMonsterZonesFor(self, self->f2.bit0);
    m = (Ov002_IsZoneUsable(self->f2.bit0, self->f2.field5) == 0);
    if (n < m + 2)
        return 0;
    if (Ov002_CanSpecialSummon(self->f2.bit0) == 0)
        return 0;
    if (Ov002_CountInGrave(self->f2.bit0, 0x189E) == 0)
        return 0;
    if (Ov002_CountInGrave(self->f2.bit0, 0x18A0) == 0)
        return 0;
    if (Ov002_CountInGrave(self->f2.bit0, 0x189F) != 0)
        return 2;
    return 0;
}
