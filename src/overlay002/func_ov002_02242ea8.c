/* func_ov002_02242ea8: for outer in 0..1, inner in 0..4, if
 * Ov002_EffectFitsSlot(self,outer,inner)!=0 forward to
 * Ov002_QueueAddSlotEffect(outer,inner,0x1518,2,self->field9); then
 * self->f8 = 1. */
typedef unsigned short u16;
typedef struct { u16 f0, f2; u16 : 6; u16 field9 : 9; u16 : 1; u16 f6, f8; } Obj;
extern int Ov002_EffectFitsSlot(void *self, int a, int b);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);

void func_ov002_02242ea8(Obj *self) {
    int outer;
    for (outer = 0; outer < 2; outer++) {
        int inner;
        for (inner = 0; inner <= 4; inner++) {
            if (Ov002_EffectFitsSlot(self, outer, inner) != 0) {
                Ov002_QueueAddSlotEffect(outer, inner, 0x1518, 2, self->field9);
            }
        }
    }
    self->f8 = 1;
}
