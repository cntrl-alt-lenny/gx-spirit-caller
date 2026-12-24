/* func_ov002_02242dc0: for outer in 0..1, inner in 0..4, if
 * func_ov002_022574e0(self,outer,inner)!=0 forward to
 * func_ov002_021d58dc(outer,inner,0x1518,2,self->field9); then
 * self->f8 = 1. */
typedef unsigned short u16;
typedef struct { u16 f0, f2; u16 : 6; u16 field9 : 9; u16 : 1; u16 f6, f8; } Obj;
extern int func_ov002_022574e0(void *self, int a, int b);
extern void func_ov002_021d58dc(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);

void func_ov002_02242dc0(Obj *self) {
    int outer;
    for (outer = 0; outer < 2; outer++) {
        int inner;
        for (inner = 0; inner <= 4; inner++) {
            if (func_ov002_022574e0(self, outer, inner) != 0) {
                func_ov002_021d58dc(outer, inner, 0x1518, 2, self->field9);
            }
        }
    }
    self->f8 = 1;
}
