/* func_ov002_02264da0: gate on Ov002_SlotHasEffect(self,0xb,0x18fe)==0
 * (return 1); else run a fixed sequence of 4 more calls threading the
 * first's result through, then return 0. */
extern int Ov002_SlotHasEffect(void *self, int a, int b);
extern int Ov002_GetSlotEffectValue(void *self, int a, int b);
extern void Ov002_QueueShowCardEffect(void *self, int a);
extern int Ov002_QueueLoseLifePointsByEffect(void *self, int a, int b, int c);
extern void Ov002_QueueRemoveSlotEffect(void *self, int a, int b, int c);

int func_ov002_02264da0(void *self) {
    int r4;
    if (Ov002_SlotHasEffect(self, 0xb, 0x18fe) == 0) {
        return 1;
    }
    r4 = Ov002_GetSlotEffectValue(self, 0xb, 0x18fe);
    Ov002_QueueShowCardEffect(self, 0x18fe);
    Ov002_QueueLoseLifePointsByEffect(self, r4, 0, 0x18fe);
    Ov002_QueueRemoveSlotEffect(self, 0xb, 0x18fe, 0);
    return 0;
}
