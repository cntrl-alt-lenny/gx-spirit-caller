#include "../game/ov002_effect.h"
#include "../game/ov002_chain.h"

extern u32 Ov002_MoveSlotsByEffect(Ov002Effect *arg, u32 mask, int kind, int flags);

/* Like Ov002_SendSlotsToGrave, but the effect's card id, the halfword at p, reads 0 during the
 * call. */
void Ov002_SendSlotsWithoutSourceId(Ov002Effect *p, int arg1) {
    unsigned short saved = p->id;
    p->id = 0;
    Ov002_MoveSlotsByEffect(p, arg1, GRAVE, 0);
    p->id = saved;
}
