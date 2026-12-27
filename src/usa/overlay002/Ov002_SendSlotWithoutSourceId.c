#include "game/ov002_areas.h"

/* Ov002_SendSlotWithoutSourceId: test bit (arg2 + arg1*16) of arg0's type-14 mask while its
 * +0 word is temporarily zeroed (restored after). */
#include "ov002_core.h"
extern int Ov002_MoveSlotsByEffect(int a, int mask, int kind, int flags);
int Ov002_SendSlotWithoutSourceId(void *arg0, int arg1, int arg2) {
    int mask = 1 << (arg2 + arg1 * 16);
    u16 saved = *(u16 *)arg0;
    int r;
    *(u16 *)arg0 = 0;
    r = (Ov002_MoveSlotsByEffect((int)arg0, mask, GRAVE, 0) & mask) != 0;
    *(u16 *)arg0 = saved;
    return r;
}
