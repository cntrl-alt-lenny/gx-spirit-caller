#include "game/ov002_areas.h"

/* Ov002_DestroySlots: 4-insn thunk to Ov002_MoveSlotsByEffect. */

extern int Ov002_MoveSlotsByEffect(int a, int mask, int kind, int flags);

int Ov002_DestroySlots(int a, int b) {
    return Ov002_MoveSlotsByEffect(a, b, GRAVE, 2);
}
