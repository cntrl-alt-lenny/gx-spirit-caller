typedef unsigned short u16;

struct Self {
    char _pad0[6];
    struct {
        u16 lo : 8;
        u16 hi : 8;
    } f6;
};

extern int Ov002_IsTargetStillThere(void *self, int idx, int *out);
extern int Ov002_EffectStillFitsSlot(void *effect, int player, int slot);
extern int func_ov002_021c2084(void *card, int side, int slot, int check);
extern int Ov002_DestroySlots(void *self, int mask);

/* Ov002_DestroyValidTargetSlots: same Ov002_ResolveDestroyUpToTwoTargets mask-accumulate family
 * shape, but bounded by self's field6 LOW byte (not a fixed count) and
 * with an extra constant-1 4th arg to func_ov002_021c2084; result is
 * forwarded from Ov002_DestroySlots(self, mask). */
int Ov002_DestroyValidTargetSlots(struct Self *self) {
    int mask = 0;
    int i;
    int out;

    for (i = 0; i < self->f6.lo; i++) {
        if (Ov002_IsTargetStillThere(self, i, &out) != 0) {
            int lo = out & 0xff;
            int hi = ((u16)out >> 8) & 0xff;
            if (Ov002_EffectStillFitsSlot(self, lo, hi) != 0) {
                if (func_ov002_021c2084(self, lo, hi, 1) != 0)
                    mask |= 1 << (hi + (lo << 4));
            }
        }
    }

    return Ov002_DestroySlots(self, mask);
}
