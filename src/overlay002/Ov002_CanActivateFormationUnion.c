/* Ov002_CanActivateFormationUnion: state-machine step; two guarded
 * Ov002_CountFittingSlots checks around a func_ov002_021ff3bc call. */
typedef unsigned short u16;
struct S02206268 { short pad0; u16 bit0 : 1; u16 rest : 15; char pad4[8]; short state; };
extern int Ov002_FindFreeSpellZone(int bit0);
extern int Ov002_CountFittingSlots(struct S02206268 *self);
extern int func_ov002_021ff3bc(struct S02206268 *self, int arg1);

int Ov002_CanActivateFormationUnion(struct S02206268 *self, int arg1) {
    self->state = 1;
    if (Ov002_FindFreeSpellZone(self->bit0) >= 0) {
        if (Ov002_CountFittingSlots(self) != 0) return 2;
    }
    self->state = 2;
    if (func_ov002_021ff3bc(self, arg1) != 0) {
        if (Ov002_CountFittingSlots(self) != 0) return 2;
    }
    return 0;
}
