#include "../game/ov002_effect.h"

typedef unsigned char u8;

extern u16 Ov002_GetTargetSlot(Ov002Effect *effect, int index);

/* targetCount, read with the shift pair that the bytes need. */
#define TARGET_COUNT(effect) ((int)((u32)(*(u16 *)((char *)(effect) + 6) << 24) >> 24))

int Ov002_HasChosenSlot(Ov002Effect *n, u32 a, u32 b) {
    int i;
    u16 key;
    u8 lo, hi;
    i = 0;
    if (TARGET_COUNT(n) > 0) {
        lo = a;
        hi = b;
        key = (u16)(lo | (hi << 8));
        do {
            if (key == Ov002_GetTargetSlot(n, i)) {
                return 1;
            }
            i++;
        } while (i < TARGET_COUNT(n));
    }
    return 0;
}
