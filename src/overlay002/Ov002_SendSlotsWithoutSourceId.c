#include "game/ov002_areas.h"

/* Ov002_SendSlotsWithoutSourceId: C-42 — save+clear u16 field + helper + restore.
 *
 *   ldrh r4, [r5]; mov r3, #0; mov r2, #14; strh r3, [r5]
 *   bl Ov002_MoveSlotsByEffect(self, r1_unchanged, 14, 0)
 *   strh r4, [r5]; pop
 */

extern unsigned int Ov002_MoveSlotsByEffect(void *self, int mask, int kind, int flags);

void Ov002_SendSlotsWithoutSourceId(unsigned short *p, int arg1) {
    unsigned short saved = *p;
    *p = 0;
    Ov002_MoveSlotsByEffect(p, arg1, GRAVE, 0);
    *p = saved;
}
