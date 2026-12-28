#include "../game/ov002_chain.h"

extern u32 Ov002_MoveSlotsByEffect(Ov002Effect *arg, u32 mask, int kind, int flags);

/* Like Ov002_SendSlotsToGrave, but the effect's card id, the halfword at p, reads 0 during the
 * call. */
void Ov002_SendSlotsWithoutSourceId(unsigned short *p, int arg1) {
    unsigned short saved = *p;
    *p = 0;
    Ov002_MoveSlotsByEffect((Ov002Effect *)p, arg1, GRAVE, 0);
    *p = saved;
}
