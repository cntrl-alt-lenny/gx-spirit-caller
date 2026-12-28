/* Ov002_ResolveApplyBattleEffectOnEvent13: tag6 bitfield + helper-tail (return 0 variant). */
struct FuncOv00202221f9cSelf {
    unsigned short f0;
    struct {
        unsigned short pad  : 6;
        unsigned short tag6 : 6;
        unsigned short top  : 4;
    } f2;
};

struct Ov002Effect;
extern int Ov002_ResolveApplySelfBattleEffect(struct FuncOv00202221f9cSelf *effect, struct Ov002Effect *arg);

int Ov002_ResolveApplyBattleEffectOnEvent13(struct FuncOv00202221f9cSelf *self, struct Ov002Effect *arg) {
    if (self->f2.tag6 != 0xd) return 0;
    return Ov002_ResolveApplySelfBattleEffect(self, arg);
}
