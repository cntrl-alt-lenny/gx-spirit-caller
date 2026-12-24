/* Ov002_SendSlotsToGrave: 4-insn thunk to Ov002_MoveSlotsByEffect. */

extern int Ov002_MoveSlotsByEffect(int a, int b, int c, int d);

int Ov002_SendSlotsToGrave(int a, int b) {
    return Ov002_MoveSlotsByEffect(a, b, 14, 0);
}
