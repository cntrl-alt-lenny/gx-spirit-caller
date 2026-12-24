/* Ov002_AiUsesRavielLordOfPhantasms: gate on Ov002_CanStillEnterBattlePhase(self->b0), then on the
 * per-(b0&1)-row, idx-indexed (bits[5:1] of u16@2, 20-byte stride)
 * data_ov002_022cf0c2 entry being zero, then on
 * Ov002_PassesAttackRestrictions(b0,idx,1), finally returns whether
 * Ov002_CountSlotMatches(b0,0x195a) > 0. */
typedef struct {
    unsigned short f0;
    unsigned short b0 : 1;
    unsigned short idx : 5;
} SelfIdx;

extern unsigned short data_ov002_022cf0c2[];
extern int Ov002_CanStillEnterBattlePhase(int b0);
extern int Ov002_PassesAttackRestrictions(int b0, int idx, int one);
extern int Ov002_CountSlotMatches(int b0, int arg2);

int Ov002_AiUsesRavielLordOfPhantasms(SelfIdx *self) {
    int rowOff, idx;

    if (Ov002_CanStillEnterBattlePhase(self->b0) == 0)
        return 0;

    rowOff = (self->b0 & 1) * 0x868;
    idx = self->idx;
    if (*(unsigned short *)((char *)data_ov002_022cf0c2 + rowOff + idx * 20) != 0)
        return 0;

    if (Ov002_PassesAttackRestrictions(self->b0, idx, 1) != 0) {
        return Ov002_CountSlotMatches(self->b0, 0x195a) > 0;
    }
    return 0;
}
