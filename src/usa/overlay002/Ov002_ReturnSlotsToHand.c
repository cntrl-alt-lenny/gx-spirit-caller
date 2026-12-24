/* Ov002_ReturnSlotsToHand: 4-insn thunk to Ov002_MoveSlotsByEffect. */

extern int Ov002_MoveSlotsByEffect(int a, int b, int c, int d);

int Ov002_ReturnSlotsToHand(int a, int b) {
    return Ov002_MoveSlotsByEffect(a, b, 11, 0);
}
