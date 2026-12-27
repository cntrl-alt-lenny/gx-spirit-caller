/* Ov002_ResolveTwoProngedAttack: gated variant of the Ov002_ResolveDestroyUpToTwoTargets family
 * (same Ov002_IsTargetStillThere/Ov002_EffectStillFitsSlot mask-accumulate shape,
 * "DECL-ORDER: i+out before mask" + "(u16)out>>8 3-shift" recipe). Only
 * runs when self's field6 top byte == 3 (also the loop bound); after the
 * loop, gates the final Ov002_DestroySlots(self, mask) dispatch on
 * Ov002_CountSetBits(mask) == 3. */
typedef unsigned short u16;

struct Self {
    char _pad0[6];
    struct {
        unsigned short lo : 8;
        unsigned short hi : 8;
    } f6;
};

extern int Ov002_IsTargetStillThere(void *self, int idx, int *out);
extern int Ov002_EffectStillFitsSlot(void *effect, int player, int slot);
extern int Ov002_CountSetBits(int bits);
extern int Ov002_DestroySlots(void *self, int mask);

int Ov002_ResolveTwoProngedAttack(struct Self *self) {
    int i;
    int out;
    int mask;

    if (self->f6.hi != 3)
        goto tail;

    mask = 0;
    for (i = 0; i < self->f6.hi; i++) {
        if (Ov002_IsTargetStillThere(self, i, &out) != 0) {
            int lo = out & 0xff;
            int hi = ((u16)out >> 8) & 0xff;
            if (Ov002_EffectStillFitsSlot(self, lo, hi) != 0)
                mask |= 1 << (hi + (lo << 4));
        }
    }

    if (Ov002_CountSetBits(mask) == 3)
        Ov002_DestroySlots(self, mask);

tail:
    return 0;
}
