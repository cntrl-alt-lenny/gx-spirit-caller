/* Ov002_ResolveMillOneOpponentCard: helper(1-bit0, 1, 1); return 0.
 *
 *   ldrh r0; mov r1, #1; mov r2, r1 (=1); lsl/lsr; rsb r0, r0, #1
 *   bl helper(1-bit0, 1, 1); mov r0, #0; pop
 */

struct F02226838_F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};
struct F02226838_Self {
    unsigned short pad0;
    struct F02226838_F2 f2;
};

extern void Ov002_SendDeckTopToGrave(unsigned int v, unsigned int one, unsigned int one2);

int Ov002_ResolveMillOneOpponentCard(struct F02226838_Self *self) {
    Ov002_SendDeckTopToGrave(1 - self->f2.bit0, 1, 1);
    return 0;
}
