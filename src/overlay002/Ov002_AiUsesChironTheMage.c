/* Ov002_AiUsesChironTheMage: helper(bit0, 0x19a4) == 0.
 */

struct F02295c10_F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};
struct F02295c10_Self {
    unsigned short pad0;
    struct F02295c10_F2 f2;
};

extern int Ov002_CountInHand(unsigned int bit, unsigned int code);

int Ov002_AiUsesChironTheMage(struct F02295c10_Self *self) {
    return Ov002_CountInHand(self->f2.bit0, 0x19a4) == 0;
}
