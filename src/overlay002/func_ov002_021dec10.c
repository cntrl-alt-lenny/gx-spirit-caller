#include "game/ov002_areas.h"

/* func_ov002_021dec10: `b & Ov002_MoveSlotsByEffect(a, b, 0xe, 0x1000)`. */

extern int Ov002_MoveSlotsByEffect(int a, int mask, int kind, int flags);

int func_ov002_021dec10(int a, int b) {
    int r = Ov002_MoveSlotsByEffect(a, b, GRAVE, 0x1000);
    return b & r;
}
