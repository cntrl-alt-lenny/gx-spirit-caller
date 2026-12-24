/* func_ov002_02204bdc: C-39b 2-bitfield helper + early-return + tail-call.
 *
 * Sibling shape of Ov002_AiUsesMiracleJurassicEgg with different helpers and cmp threshold.
 */

struct F02204bdc_F2 {
    unsigned short bit0   : 1;
    unsigned short multi5 : 5;
    unsigned short rest   : 10;
};
struct F02204bdc_Self { unsigned short f0; struct F02204bdc_F2 f2; };

extern int Ov002_GetSlotCounterBelowLimit(unsigned int bit, unsigned int multi);
extern int func_ov002_02205e08(struct F02204bdc_Self *self, int arg1);

int func_ov002_02204bdc(struct F02204bdc_Self *self, int arg1) {
    if (Ov002_GetSlotCounterBelowLimit(self->f2.bit0, self->f2.multi5) < 2) return 0;
    return func_ov002_02205e08(self, arg1);
}
