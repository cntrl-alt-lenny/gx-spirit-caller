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
extern int func_ov002_021ca3f0(int bit, int code);
extern int Ov002_CountFreeMonsterZonesFor(struct Func02206b88Self *self, int v);

int Ov002_CanActivateOjamaTrio(struct Func02206b88Self *self) {
    if (Ov002_CanSpecialSummon(self->f2.bit0) == 0)
        return 0;
    if (func_ov002_021ca3f0(self->f2.bit0, 0x1670) == 0)
        return 0;
    return Ov002_CountFreeMonsterZonesFor(self, 1 - self->f2.bit0) >= 3;
}
