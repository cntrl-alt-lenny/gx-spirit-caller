#include "../game/match_record.h"

extern int func_0204bfd8(void);
extern void func_0204c0ac(void);
extern void *func_0204cdc8(int a0);
/* The caller consumes r0 as the result; the existing void definition loses it. */
extern int func_0204d3c4(int a0);
extern int func_020624bc(int *p);
/* This caller supplies a handle although the existing definition ignores it. */
extern void func_02065714(int handle);

void func_0204c16c(void) {
    DwcMatch_GetWork()->unk204 = 0;
    if (DwcMatch_GetWork()->state == 2) {
        func_0204c0ac();
        return;
    }
    DwcMatch_GetWork()->unk1a1 = 1;
    if (DwcMatch_GetWork()->mode == 3) {
        DwcMatch_GetWork()->unk1a1 = 1;
        if (DwcMatch_GetWork()->count != 0) {
            func_020624bc(**(int ***)((char *)DwcMatch_GetWork() + 4));
        } else {
            if (func_0204d3c4((int)func_0204cdc8(DwcMatch_GetWork()->unkf4[0])) != 0) return;
        }
        func_0204c0ac();
        return;
    }
    if (DwcMatch_GetWork()->state == 4 || DwcMatch_GetWork()->state == 5 || DwcMatch_GetWork()->state == 6 ||
        DwcMatch_GetWork()->state == 7 || DwcMatch_GetWork()->state == 0xb || DwcMatch_GetWork()->state == 0xc) {
        if (DwcMatch_GetWork()->unk1fc != 0) {
            if (func_0204d3c4((int)func_0204cdc8(DwcMatch_GetWork()->unkf4[0])) != 0) return;
        }
        if (func_0204d3c4(func_0204bfd8()) != 0) return;
    }
    if (DwcMatch_GetWork()->unk194 != 0) {
        func_02065714(DwcMatch_GetWork()->unk194);
        DwcMatch_GetWork()->unk194 = 0;
    }
    if (DwcMatch_GetWork()->count != 0) {
        DwcMatch_GetWork()->unk1a1 = 1;
        func_020624bc(**(int ***)((char *)DwcMatch_GetWork() + 4));
    }
    func_0204c0ac();
}
