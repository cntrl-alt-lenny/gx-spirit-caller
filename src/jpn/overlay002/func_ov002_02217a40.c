extern int Ov002_GetFittingSlots(void *self);
extern int Ov002_ReturnSlotsToHand(void *self, int n);

int func_ov002_02217a40(void *self) {
    Ov002_ReturnSlotsToHand(self, Ov002_GetFittingSlots(self));
    return 0;
}
