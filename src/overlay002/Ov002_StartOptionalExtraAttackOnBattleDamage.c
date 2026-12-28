/* Ov002_StartOptionalExtraAttackOnBattleDamage: tag6 bitfield + helper-tail. */
struct FuncOv002021fb114Self {
    unsigned short f0;
    struct {
        unsigned short pad  : 6;
        unsigned short tag6 : 6;
        unsigned short top  : 4;
    } f2;
};

struct Ov002Effect;
extern int Ov002_StartOptionalExtraAttack(struct FuncOv002021fb114Self *effect, struct Ov002Effect *previous);

int Ov002_StartOptionalExtraAttackOnBattleDamage(struct FuncOv002021fb114Self *self, struct Ov002Effect *arg) {
    if (self->f2.tag6 != 0xf) return 1;
    return Ov002_StartOptionalExtraAttack(self, arg);
}
