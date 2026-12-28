/* Ov002_ResolveSilentMagicianLV4: tag6 + if-else 2 helpers. */
struct F0222f78cSelf {
    unsigned short f0;
    struct { unsigned short pad:6; unsigned short tag6:6; unsigned short top:4; } f2;
};
extern int Ov002_ResolveAddOneSelfCounter(struct F0222f78cSelf *effect);
struct Ov002Effect;
extern int Ov002_ResolveSummonNamedListChoice(struct F0222f78cSelf *effect, struct Ov002Effect *previous);
int Ov002_ResolveSilentMagicianLV4(struct F0222f78cSelf *self, struct Ov002Effect *arg) {
    if (self->f2.tag6 == 0x19) {
        return Ov002_ResolveAddOneSelfCounter(self);
    }
    return Ov002_ResolveSummonNamedListChoice(self, arg);
}
