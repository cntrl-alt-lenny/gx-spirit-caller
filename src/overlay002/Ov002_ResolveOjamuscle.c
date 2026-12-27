/* Recheck the target after destroying the selected monsters. Each set bit adds 1000. */

extern int Ov002_FitsSlotFaceUpMonsterForMassDestruction(void *effect, int player, int slot);
extern int Ov002_GetSlotMaskWhere(void *effect, void *test);
extern int Ov002_DestroySlots(void *self, int a);
extern int Ov002_IsTargetStillThere(void *self, int idx, int out);
struct node;
extern unsigned short Ov002_GetTargetSlot(struct node *self, int a);
extern int Ov002_EffectStillFitsSlot(void *effect, int player, int slot);
extern int Ov002_CountSetBits(int bits);
extern int func_ov002_021d5a08(void *self, int a, int b, unsigned short word0,
                               unsigned short c, unsigned short d);

typedef struct {
    unsigned short word0;
} func_ov002_02233d2c_t;

int Ov002_ResolveOjamuscle(func_ov002_02233d2c_t *self) {
    int r1v = Ov002_GetSlotMaskWhere(self, (void *)Ov002_FitsSlotFaceUpMonsterForMassDestruction);
    int r7 = Ov002_DestroySlots(self, r1v);

    if (Ov002_IsTargetStillThere(self, 0, 0) != 0) {
        int packed = Ov002_GetTargetSlot((struct node *)self, 0);
        int byte0 = packed & 0xff;
        unsigned short lo16 = (unsigned short)packed;
        int byte1 = (lo16 >> 8) & 0xff;

        if (Ov002_EffectStillFitsSlot(self, byte0, byte1) != 0) {
            int val = Ov002_CountSetBits(r7) * 1000;
            unsigned short trunc = (unsigned short)val;
            func_ov002_021d5a08(self, byte0, byte1, self->word0, 3, trunc);
        }
    }

    return 0;
}
