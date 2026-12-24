/* Ov002_RemoveSlotsFromPlay: 4-insn thunk to Ov002_MoveSlotsByEffect. */

extern int Ov002_MoveSlotsByEffect(int a, int b, int c, int d);

int Ov002_RemoveSlotsFromPlay(int a, int b, int c) {
    return Ov002_MoveSlotsByEffect(a, b, 15, c);
}
