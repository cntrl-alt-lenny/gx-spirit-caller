/* Ov002_ResolveTheBistroButcher: helper(1-bit0, 2); return 0.
 *
 *   ldrh r0; mov r1, #2; lsl/lsr → bit0; rsb r0, r0, #1 → !bit0
 *   bl helper(!bit0, 2); mov r0, #0; pop
 */

struct F02212b34_F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};
struct F02212b34_Self {
    unsigned short pad0;
    struct F02212b34_F2 f2;
};

extern int Ov002_DrawCards(unsigned int player, unsigned int count);

int Ov002_ResolveTheBistroButcher(struct F02212b34_Self *self) {
    Ov002_DrawCards(1 - self->f2.bit0, 2);
    return 0;
}
