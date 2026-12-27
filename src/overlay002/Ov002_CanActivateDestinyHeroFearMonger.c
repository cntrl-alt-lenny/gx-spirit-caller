/* Ov002_CanActivateDestinyHeroFearMonger: C-39b sibling of 0220bcdc with different helpers. */

struct F0220d02c_F2 { unsigned short bit0 : 1; unsigned short rest : 15; };
struct F0220d02c_F4 {
    unsigned short pad6   : 6;
    unsigned short field9 : 9;
    unsigned short top    : 1;
};
struct F0220d02c_Self {
    unsigned short f0;
    struct F0220d02c_F2 f2;
    struct F0220d02c_F4 f4;
};

extern int Ov002_FindInGrave(unsigned int player, unsigned int copy);
extern int Ov002_CanActivateSpecialSummonFromList(struct F0220d02c_Self *effect, int arg1);

int Ov002_CanActivateDestinyHeroFearMonger(struct F0220d02c_Self *self, int arg1) {
    if (Ov002_FindInGrave(self->f2.bit0, self->f4.field9) < 0) return 0;
    return Ov002_CanActivateSpecialSummonFromList(self, arg1);
}
