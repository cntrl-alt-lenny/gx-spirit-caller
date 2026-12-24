/* Ov002_DestroySlots: 4-insn thunk to Ov002_MoveSlotsByEffect. */

extern int Ov002_MoveSlotsByEffect(int a, int b, int c, int d);

int Ov002_DestroySlots(int a, int b) {
    return Ov002_MoveSlotsByEffect(a, b, 14, 2);
}
