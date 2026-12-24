/* func_ov002_02217b30: C-42 — sibling of 0220e75c (different 2nd helper). */

extern int Ov002_GetFittingSlots(void *self);
extern int Ov002_ReturnSlotsToHand(void *self, int n);

int func_ov002_02217b30(void *self) {
    Ov002_ReturnSlotsToHand(self, Ov002_GetFittingSlots(self));
    return 0;
}
