#include "game/ov004_core.h"

extern int data_ov004_022915e8;

extern int func_0202046c(void);
extern void func_0201d364(void);
extern void func_0201d050(int x);
extern void func_0201d384(void);
extern void func_02037208(int a, int b, int c, int d);
extern void *func_0208e0a0(void);
extern void func_02094504(int a, void *b, int c);

void func_ov004_021cc97c(void) {
    Ov004Scene *t = &data_ov004_0220b500;
    void *p;

    t->unk9c = 0;
    t->unka0 = 0;

    if (func_0202046c() != 0) {
        func_0201d364();
        func_0201d050(0);
    } else {
        func_0201d384();
    }

    int flag = data_ov004_022915e8 ? 1 : 0;
    if (flag == 0) {
        if (func_0202046c() != 0) {
            t->step = 1;
        } else {
            t->nextScreen = 0xb;
        }
        func_02037208(0x42, -1, 0, 1);
    }

    if (t->unk94 == 0) {
        return;
    }

    p = func_0208e0a0();
    func_02094504(0, (char *)p + 0x200, 0x280);
    t->unk94 = 0;
    t->unk74 = 0;
}
