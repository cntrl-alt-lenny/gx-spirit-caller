#include <nitro/types.h>

typedef struct {
    u16 f_0;
    u16 f_2;
} Self02228fac;

extern int  func_ov002_0223df38(void *self, int flag, int *outPtr);
extern u16  func_ov002_0223de94(void *self, int idx);
extern int  func_ov002_0225764c(void *self, int a, int b);
extern void func_ov002_021d59cc(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern int  func_ov002_021e276c(int a0, int a1, int a2, int a3);

#define BIT0(x) (((unsigned)((x) << 31)) >> 31)

int func_ov002_02228fac(Self02228fac *self) {
    int lo, hi;
    unsigned short v16;
    int r;

    if (!func_ov002_0223df38(self, 0, 0)) {
        goto ret0;
    }

    r = func_ov002_0223de94(self, 0);
    lo = r & 0xff;
    v16 = (unsigned short)r;
    hi = (v16 >> 8) & 0xff;

    if (!func_ov002_0225764c(self, lo, hi)) {
        goto ret0;
    }

    func_ov002_021d59cc(lo, hi, self->f_0, 2, 0);
    func_ov002_021e276c(1 - BIT0(self->f_2), self->f_0, 1, 0);
ret0:
    return 0;
}
