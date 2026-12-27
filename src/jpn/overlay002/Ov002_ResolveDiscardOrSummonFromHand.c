/* Ov002_ResolveDiscardOrSummonFromHand: tag6 bitfield + if-else 2 helpers (gotcha 7). */
struct F02226be0Self {
    unsigned short f0;
    struct {
        unsigned short pad  : 6;
        unsigned short tag6 : 6;
        unsigned short top  : 4;
    } f2;
};

extern int Ov002_ResolveRandomOpponentDiscard(struct F02226be0Self *effect, int arg);
extern int Ov002_ResolveSpecialSummonFromHand(struct F02226be0Self *effect, int previous);

int Ov002_ResolveDiscardOrSummonFromHand(struct F02226be0Self *self, int arg) {
    if (self->f2.tag6 == 0xf) {
        return Ov002_ResolveRandomOpponentDiscard(self, arg);
    }
    return Ov002_ResolveSpecialSummonFromHand(self, arg);
}
