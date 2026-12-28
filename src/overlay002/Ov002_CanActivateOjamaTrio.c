/* Ov002_CanActivateOjamaTrio: three guards on self->f2.bit0:
 * require Ov002_CanSpecialSummon(bit0), require 021ca3f0(bit0, 0x1670), then report
 * Ov002_CountFreeMonsterZonesFor(self, 1 - bit0) >= 3. */

struct Func02206b88F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};

struct Func02206b88Self {
    unsigned short pad0;
    struct Func02206b88F2 f2;
};

extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);
extern int Ov002_CountFreeMonsterZonesFor(const void *unusedEffect, int player);

int Ov002_CanActivateOjamaTrio(struct Func02206b88Self *self) {
    if (Ov002_CanSpecialSummon(self->f2.bit0) == 0)
        return 0;
    if (Ov002_IsSummonTypeAndAttributeAllowed(self->f2.bit0, 0x1670) == 0)
        return 0;
    return Ov002_CountFreeMonsterZonesFor(self, 1 - self->f2.bit0) >= 3;
}
