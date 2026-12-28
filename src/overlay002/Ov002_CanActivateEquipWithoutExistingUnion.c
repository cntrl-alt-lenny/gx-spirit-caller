/* Ov002_CanActivateEquipWithoutExistingUnion: gate on Ov002_FindAttachedUnion(b0, bits1_5, 0) == 0xffff,
 * then return Ov002_FindFreeSpellZone(b0) >= 0. */
struct S02205d70 { char _pad[2]; unsigned short b0 : 1; unsigned short bits1_5 : 5; unsigned short _r : 10; };
extern unsigned short Ov002_FindAttachedUnion(int player, int slot, int requireActive);
extern int Ov002_FindFreeSpellZone(int self);

int Ov002_CanActivateEquipWithoutExistingUnion(struct S02205d70 *self) {
    if (Ov002_FindAttachedUnion(self->b0, self->bits1_5, 0) != 0xffff) return 0;
    return Ov002_FindFreeSpellZone(self->b0) >= 0;
}
