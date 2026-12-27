/* Ov002_CanActivateSelfTributeWithTwoCounters: C-39b 2-bitfield helper + early-return + tail-call.
 *
 * Sibling shape of Ov002_AiUsesMiracleJurassicEgg with different helpers and cmp threshold.
 */

struct F02204bdc_F2 {
    unsigned short bit0   : 1;
    unsigned short multi5 : 5;
    unsigned short rest   : 10;
};
struct F02204bdc_Self { unsigned short f0; struct F02204bdc_F2 f2; };

extern int Ov002_GetSlotCounterBelowLimit(unsigned int player, unsigned int idx);
extern int Ov002_CanActivateTributeSelfToSpecialSummon(struct F02204bdc_Self *self, int arg1);

int Ov002_CanActivateSelfTributeWithTwoCounters(struct F02204bdc_Self *self, int arg1) {
    if (Ov002_GetSlotCounterBelowLimit(self->f2.bit0, self->f2.multi5) < 2) return 0;
    return Ov002_CanActivateTributeSelfToSpecialSummon(self, arg1);
}
