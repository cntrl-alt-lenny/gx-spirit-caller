extern int Ov002_GetFittingSlots(void *effect);
extern int Ov002_SendSlotsToGrave(void *self, int n);

int Ov002_ResolveChimeratechOverdragon(void *self) {
    Ov002_SendSlotsToGrave(self, Ov002_GetFittingSlots(self));
    return 0;
}
