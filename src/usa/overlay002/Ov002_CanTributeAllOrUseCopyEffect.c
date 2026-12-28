/* Ov002_CanTributeAllOrUseCopyEffect: branch on self+0x2's bits[13:12]. When ==2:
 * gate chain (Ov002_CanSpecialSummon, Ov002_CountInHand, Ov002_CountTributableMonstersExcept) then
 * compare Ov002_CountMonsters's
 * result. Otherwise: return Ov002_GetCopyEffectValue(self+0x4's bits[14:6],
 * self->f0) > 0.
 */
struct Self0220 {
    unsigned short f0;    /* +0 */
    unsigned short b0 : 1;  /* +2 */
    unsigned short : 11;
    unsigned short twobit : 2;
    unsigned short : 2;
    unsigned short : 6;      /* +4 */
    unsigned short ninebit : 9;
    unsigned short : 1;
};

extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_CountInHand(int player, int cardId);
extern int Ov002_CountTributableMonstersExcept(int self, int excludeKey);
extern int Ov002_CountMonsters(int player);
extern int Ov002_GetCopyEffectValue(int copy, int effectId);

int Ov002_CanTributeAllOrUseCopyEffect(struct Self0220 *self) {
    int last;

    if (self->twobit == 2) {
        if (Ov002_CanSpecialSummon(self->b0) == 0)
            return 0;
        if (Ov002_CountInHand(self->b0, self->f0) == 0)
            return 0;

        last = Ov002_CountTributableMonstersExcept(self->b0, -1);
        if (last != 0) {
            return last == Ov002_CountMonsters(self->b0);
        }
        return 0;
    }

    return Ov002_GetCopyEffectValue(self->ninebit, self->f0) > 0;
}
