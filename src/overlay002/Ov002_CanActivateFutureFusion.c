/* Ov002_CanActivateFutureFusion: self's packed u16 at +2 carries b0(bit0), idx
 * (bits[5:1]), mode (bits[13:12]). mode!=0 forwards to
 * Ov002_SlotHasCurrentTurnEffect(b0,idx,self->f0). mode==0 gates on
 * Ov002_CountFreeMonsterZones(b0) then a per-(b0&1)-row check of
 * data_ov002_022cf184/cf17c. */
typedef struct {
    unsigned short f0;
    unsigned short b0 : 1;
    unsigned short idx : 5;
    unsigned short     : 6;
    unsigned short mode : 2;
    unsigned short      : 2;
} SelfD144;

extern int Ov002_CountFreeMonsterZones(int b0);
extern int Ov002_SlotHasCurrentTurnEffect(int player, int slot, int effectId);
extern int data_ov002_022cf184[];
extern int data_ov002_022cf17c[];

int Ov002_CanActivateFutureFusion(SelfD144 *self) {
    int rowOff;

    if (self->mode != 0)
        goto special;

    if (Ov002_CountFreeMonsterZones(self->b0) == 0)
        return 0;

    rowOff = (self->b0 & 1) * 0x868;
    if (*(int *)((char *)data_ov002_022cf184 + rowOff) == 0)
        return 0;
    return *(int *)((char *)data_ov002_022cf17c + rowOff) != 0;

special:
    return Ov002_SlotHasCurrentTurnEffect(self->b0, self->idx, self->f0) != 0;
}
