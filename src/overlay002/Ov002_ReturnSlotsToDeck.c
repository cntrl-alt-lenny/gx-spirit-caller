/* Ov002_ReturnSlotsToDeck: 4-insn thunk to Ov002_MoveSlotsByEffect. */

extern int Ov002_MoveSlotsByEffect(int a, int b, int c, int d);

int Ov002_ReturnSlotsToDeck(int a, int b) {
    return Ov002_MoveSlotsByEffect(a, b, 13, 0);
}
