/* Ov002_ResolveCyberdarkKeel: tag6 + if-else 2 helpers. */
struct F02239d6cSelf {
    unsigned short f0;
    struct { unsigned short pad:6; unsigned short tag6:6; unsigned short top:4; } f2;
};
extern int Ov002_ResolveEquipGraveMonsterWithLink13(struct F02239d6cSelf *effect);
extern int Ov002_ResolveLifePointChanges(struct F02239d6cSelf *effect, int arg);
int Ov002_ResolveCyberdarkKeel(struct F02239d6cSelf *self, int arg) {
    if (self->f2.tag6 == 6) {
        return Ov002_ResolveEquipGraveMonsterWithLink13(self);
    }
    return Ov002_ResolveLifePointChanges(self, arg);
}
