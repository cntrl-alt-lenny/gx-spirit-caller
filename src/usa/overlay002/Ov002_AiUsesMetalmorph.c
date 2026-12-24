/* Ov002_AiUsesMetalmorph: helper(bit0, 0xff8, -1) > 0. Sibling of
 * Ov002_AiRepliesWithDisturbanceStrategy.
 */

struct F02294158_F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};
struct F02294158_Self {
    unsigned short pad0;
    struct F02294158_F2 f2;
};

extern int Ov002_CountActiveCardsOf(unsigned int bit, unsigned int code, int mask);

int Ov002_AiUsesMetalmorph(struct F02294158_Self *self) {
    return Ov002_CountActiveCardsOf(self->f2.bit0, 0xff8, ~0) > 0;
}
