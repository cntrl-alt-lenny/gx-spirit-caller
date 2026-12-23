#include "../game/ov004_core.h"

extern char data_ov004_02291388[];
extern void func_0201cffc(void *p);
extern int func_02034768(void);
extern int func_020371b8(int a0, int a1, int a2, int a3);
extern void func_ov004_021c9cac(int x);
extern void func_ov004_021c9e10(int selfv);
extern void func_ov004_021d8be4(void *rec);
extern int func_ov004_021d9734(void);
extern void func_ov004_021d9768(void);
extern void func_ov004_021d9984(void);

int func_ov004_021d9b44(void) {
    Ov004Scene *b;
    data_ov004_0220b2a0.unk3bd8 = -1;
    b = &data_ov004_0220b2a0;
    if (b->fade == 0) {
        if (func_02034768() == 0) func_ov004_021c9cac(1);
        switch (b->step) {
        case 4:
            func_0201cffc(0);
            if (b->unk220) {
                func_ov004_021d8be4(data_ov004_02291388);
                func_ov004_021c9e10(0xe1);
                ++b->step;
            }
            break;
        case 5:
            func_ov004_021d9768();
            if (b->unk224) ++b->unk224;
            if (b->unk228) ++b->unk228;
            if (b->unk224 > 30 && b->unk228 > 30) {
                if (func_ov004_021d9734()) {
                    b->unk234 = 1;
                    switch (b->unk22c) {
                    case 0: func_0201cffc((void *)1); break;
                    case 1: func_0201cffc((void *)2); break;
                    }
                    ++b->step;
                    b->unk78 = 1;
                } else {
                    b->unk228 = 0;
                    b->unk224 = 0;
                    func_ov004_021c9e10(0xea);
                    func_020371b8(0x42, -1, 0, 1);
                }
            }
            break;
        }
    }
    func_ov004_021d9984();
    return 0;
}
