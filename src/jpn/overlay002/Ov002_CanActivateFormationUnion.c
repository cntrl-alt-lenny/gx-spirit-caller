/* Ov002_CanActivateFormationUnion: state-machine step; two guarded
 * Ov002_CountFittingSlots checks around a Ov002_CanActivateSpecialSummonWithFreeZone call. */
typedef unsigned short u16;
struct S02206268 { short pad0; u16 bit0 : 1; u16 rest : 15; char pad4[8]; short state; };
extern int Ov002_FindFreeSpellZone(int self);
extern int Ov002_CountFittingSlots(struct S02206268 *effect);
struct Ov002Effect;
extern int Ov002_CanActivateSpecialSummonWithFreeZone(struct Ov002Effect *effect, struct Ov002Effect *unusedContext);

int Ov002_CanActivateFormationUnion(struct S02206268 *self, struct Ov002Effect *arg1) {
    self->state = 1;
    if (Ov002_FindFreeSpellZone(self->bit0) >= 0) {
        if (Ov002_CountFittingSlots(self) != 0) return 2;
    }
    self->state = 2;
    if (Ov002_CanActivateSpecialSummonWithFreeZone((struct Ov002Effect *)self, arg1) != 0) {
        if (Ov002_CountFittingSlots(self) != 0) return 2;
    }
    return 0;
}
