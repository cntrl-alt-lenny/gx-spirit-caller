/* Ov002_AiRepliesWithSuperRejuvenation: helper(bit0, 11, 0x14e2, 2) > 0. */

struct F022886d0_F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};
struct F022886d0_Self {
    unsigned short pad0;
    struct F022886d0_F2 f2;
};

extern int func_ov002_021b3e5c(unsigned int bit, unsigned int k, unsigned int lit, unsigned int two);

int Ov002_AiRepliesWithSuperRejuvenation(struct F022886d0_Self *self) {
    return func_ov002_021b3e5c(self->f2.bit0, 11, 0x14e2, 2) > 0;
}
