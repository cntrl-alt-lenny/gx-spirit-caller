/* Ov002_ResolveOfferingsToTheDoomed: helper1(self); helper2(bit0, 0, 1); return 0.
 *
 *   push {r4, lr}; mov r4, r0
 *   bl helper1(self)                  ; r0 still = self at this point
 *   ldrh r0, [r4, #2]; mov r1, #0; mov r2, #1; lsl/lsr → bit0
 *   bl helper2(bit0, 0, 1)
 *   mov r0, #0; pop
 */

struct F0221eea0_F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};
struct F0221eea0_Self {
    unsigned short pad0;
    struct F0221eea0_F2 f2;
};

extern int Ov002_TryDestroyFirstTarget(struct F0221eea0_Self *self);
extern void Ov002_QueueSetPlayerFlag(unsigned int player, unsigned int bit, unsigned int enabled);

int Ov002_ResolveOfferingsToTheDoomed(struct F0221eea0_Self *self) {
    Ov002_TryDestroyFirstTarget(self);
    Ov002_QueueSetPlayerFlag(self->f2.bit0, 0, 1);
    return 0;
}
