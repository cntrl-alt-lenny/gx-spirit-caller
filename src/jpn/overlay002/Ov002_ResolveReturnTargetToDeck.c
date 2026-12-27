#include <nitro/types.h>

typedef struct {
    u16 f_0;
    u16 f_2;
} Self0223163c;

extern int  Ov002_IsTargetStillThere(void *self, int idx, int *out);
struct node;
extern u16 Ov002_GetTargetSlot(struct node *self, int idx);
extern int  Ov002_EffectStillFitsSlot(void *effect, int player, int slot);
extern int Ov002_ReturnSlotToDeck(void *self, int a, int b);

int Ov002_ResolveReturnTargetToDeck(Self0223163c *self, int unused1) {
    int lo, hi;
    unsigned short v16;
    int r;

    if (!Ov002_IsTargetStillThere(self, 0, 0)) {
        goto ret0;
    }

    r = Ov002_GetTargetSlot((struct node *)self, 0);
    lo = r & 0xff;
    v16 = (unsigned short)r;
    hi = (v16 >> 8) & 0xff;

    if (!Ov002_EffectStillFitsSlot(self, lo, hi)) {
        goto ret0;
    }

    Ov002_ReturnSlotToDeck(self, lo, hi);
ret0:
    return 0;
}
