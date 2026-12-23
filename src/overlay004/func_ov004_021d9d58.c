#include "game/ov004_core.h"

extern char data_ov004_022915e8[];
extern void func_0201d050(void *p);
extern int func_020347b8(void);
extern int func_02037208(int a0, int a1, int a2, int a3);
extern void func_ov004_021c9d8c(int x);
extern void func_ov004_021c9ef0(int selfv);
extern void func_ov004_021d8cd0(void *rec);
extern int func_ov004_021d9948(void);
extern void func_ov004_021d997c(void);
extern void func_ov004_021d9b98(void);

int func_ov004_021d9d58(void) {
    Ov004Scene *b;
    data_ov004_0220b500.unk3bd8 = -1;
    b = &data_ov004_0220b500;
    if (b->fade == 0) {
        if (func_020347b8() == 0) func_ov004_021c9d8c(1);
        switch (b->step) {
        case 4:
            func_0201d050(0);
            if (b->unk220) {
                func_ov004_021d8cd0(data_ov004_022915e8);
                func_ov004_021c9ef0(0xe1);
                ++b->step;
            }
            break;
        case 5:
            func_ov004_021d997c();
            if (b->unk224) ++b->unk224;
            if (b->unk228) ++b->unk228;
            if (b->unk224 > 30 && b->unk228 > 30) {
                if (func_ov004_021d9948()) {
                    b->unk234 = 1;
                    switch (b->unk22c) {
                    case 0: func_0201d050((void *)1); break;
                    case 1: func_0201d050((void *)2); break;
                    }
                    ++b->step;
                    b->unk78 = 1;
                } else {
                    b->unk228 = 0;
                    b->unk224 = 0;
                    func_ov004_021c9ef0(0xea);
                    func_02037208(0x42, -1, 0, 1);
                }
            }
            break;
        }
    }
    func_ov004_021d9b98();
    return 0;
}
