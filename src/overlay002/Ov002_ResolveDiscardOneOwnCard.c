/* Ov002_ResolveDiscardOneOwnCard: helper(bit0, 1, 0, 0); return 0.
 *
 *   ldrh r0; mov r2, #0; mov r3, r2 (=0); lsl/lsr → bit0; mov r1, #1
 *   bl helper(bit0, 1, 0, 0); mov r0, #0; pop
 */

struct F022344a0_F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};
struct F022344a0_Self {
    unsigned short pad0;
    struct F022344a0_F2 f2;
};

extern void Ov002_RequestDiscard(unsigned int player, unsigned int count, unsigned int monstersOnly,
        unsigned int opposingEffect);

int Ov002_ResolveDiscardOneOwnCard(struct F022344a0_Self *self) {
    Ov002_RequestDiscard(self->f2.bit0, 1, 0, 0);
    return 0;
}
