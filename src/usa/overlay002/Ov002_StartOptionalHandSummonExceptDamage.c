/* Ov002_StartOptionalHandSummonExceptDamage: tag6 bitfield + helper-tail. */
struct FuncOv002021f8180Self {
    unsigned short f0;
    struct {
        unsigned short pad  : 6;
        unsigned short tag6 : 6;
        unsigned short top  : 4;
    } f2;
};

struct Ov002Effect;
extern int Ov002_StartOptionalSummonFromHand(struct FuncOv002021f8180Self *effect, struct Ov002Effect *previous);

int Ov002_StartOptionalHandSummonExceptDamage(struct FuncOv002021f8180Self *self, struct Ov002Effect *arg) {
    if (self->f2.tag6 == 0xf) return 1;
    return Ov002_StartOptionalSummonFromHand(self, arg);
}
