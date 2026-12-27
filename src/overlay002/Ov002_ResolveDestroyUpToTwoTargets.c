/* i and out have to be declared before mask to match. */
typedef unsigned short u16;
extern int  Ov002_IsTargetStillThere(void *self, int idx, int *out);
extern int  Ov002_EffectStillFitsSlot(void *effect, int player, int slot);
extern int  Ov002_DestroySlots(void *self, int mask);
int Ov002_ResolveDestroyUpToTwoTargets(void *self) {
    int i;
    int out;
    int mask = 0;
    for (i = 0; i < 2; i++) {
        if (Ov002_IsTargetStillThere(self, i, &out) != 0) {
            int lo = out & 0xff;
            int hi = ((u16)out >> 8) & 0xff;
            if (Ov002_EffectStillFitsSlot(self, lo, hi) != 0)
                mask |= 1 << (hi + (lo << 4));
        }
    }
    Ov002_DestroySlots(self, mask);
    return 0;
}
