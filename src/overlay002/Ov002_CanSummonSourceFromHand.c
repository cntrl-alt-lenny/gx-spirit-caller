/* Ov002_CanSummonSourceFromHand: C-39b helper1(bit0, f4_field9) sign-check + tail. */

struct F0220bcdc_F2 { unsigned short bit0 : 1; unsigned short rest : 15; };
struct F0220bcdc_F4 {
    unsigned short pad6   : 6;
    unsigned short field9 : 9;
    unsigned short top    : 1;
};
struct F0220bcdc_Self {
    unsigned short f0;
    struct F0220bcdc_F2 f2;
    struct F0220bcdc_F4 f4;
};

extern int Ov002_FindInHand(unsigned int bit, unsigned int field9);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(struct F0220bcdc_Self *effect, int arg1);

int Ov002_CanSummonSourceFromHand(struct F0220bcdc_Self *self, int arg1) {
    if (Ov002_FindInHand(self->f2.bit0, self->f4.field9) < 0) return 0;
    return Ov002_CanActivateSpecialSummonWithFreeZone(self, arg1);
}
