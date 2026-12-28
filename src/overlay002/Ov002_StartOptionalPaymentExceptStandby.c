/* Ov002_StartOptionalPaymentExceptStandby: tag6 bitfield + helper-tail.
 *
 *     push {r3, lr}
 *     ldrh r2, [r0, #2]; lsl/lsr → tag6
 *     cmp r2, #2; moveq r0, #1; popeq
 *     bl Ov002_StartOptionalLifePointCost
 *     pop
 *
 * Gotcha 7: 2-arg pass-through forces bitfield temp to r2.
 */
struct FuncOv002021f51b8Self {
    unsigned short f0;
    struct {
        unsigned short pad  : 6;
        unsigned short tag6 : 6;
        unsigned short top  : 4;
    } f2;
};

struct Ov002Effect;
extern int Ov002_StartOptionalLifePointCost(struct FuncOv002021f51b8Self *effect, struct Ov002Effect *previous);

int Ov002_StartOptionalPaymentExceptStandby(struct FuncOv002021f51b8Self *self, struct Ov002Effect *arg) {
    if (self->f2.tag6 == 2) return 1;
    return Ov002_StartOptionalLifePointCost(self, arg);
}
