#include "game/ov002_areas.h"

/* Ov002_RemoveSlotsFromPlay: 4-insn thunk to Ov002_MoveSlotsByEffect. */

extern int Ov002_MoveSlotsByEffect(int a, int mask, int kind, int flags);

int Ov002_RemoveSlotsFromPlay(int a, int b, int c) {
    return Ov002_MoveSlotsByEffect(a, b, REMOVED, c);
}
