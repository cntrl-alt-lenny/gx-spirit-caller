#include "game/ov002_areas.h"

/* func_ov002_021de598: test bit (arg2 + arg1*16) of the type-(14,10) mask
 * (Ov002_MoveSlotsByEffect); 0 when arg2 exceeds 10. */
#include "ov002_core.h"
extern int Ov002_MoveSlotsByEffect(int a, int mask, int kind, int flags);
int func_ov002_021de598(int arg0, int arg1, int arg2) {
    int mask = 1 << (arg2 + arg1 * 16);
    if (arg2 > 10) return 0;
    return (Ov002_MoveSlotsByEffect(arg0, mask, GRAVE, 10) & mask) != 0;
}
