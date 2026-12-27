/* Ov002_ResolveHelpoemer: C-39b sibling of Ov002_ResolveMarieTheFallenOne with different tail. */

struct F02224dd0_F2 { unsigned short bit0 : 1; unsigned short rest : 15; };
struct F02224dd0_F4 {
    unsigned short pad6   : 6;
    unsigned short field9 : 9;
    unsigned short top    : 1;
};
struct F02224dd0_Self {
    unsigned short f0;
    struct F02224dd0_F2 f2;
    struct F02224dd0_F4 f4;
};

extern int Ov002_FindInGrave(unsigned int player, unsigned int copy);
extern int Ov002_ResolveRandomOpponentDiscard(struct F02224dd0_Self *effect, int arg1);

int Ov002_ResolveHelpoemer(struct F02224dd0_Self *self, int arg1) {
    if (Ov002_FindInGrave(self->f2.bit0, self->f4.field9) < 0) return 0;
    return Ov002_ResolveRandomOpponentDiscard(self, arg1);
}
