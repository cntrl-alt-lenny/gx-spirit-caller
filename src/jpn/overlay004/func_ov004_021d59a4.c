#include "../game/ov004_core.h"

typedef struct Obj02031d0c Obj02031d0c;
extern void func_02031cb8(Obj02031d0c *node);
extern void func_020346ec(void);
extern void func_ov004_021c9cac(int x);
extern void func_ov004_021d637c(void *node);
extern int data_ov004_02291388;

static inline unsigned int is_busy(void) {
    int result;
    if (data_ov004_02291388 != 0) result = 1; else result = 0;
    return result;
}


void func_ov004_021d59a4(void *self_) {
    int *self = (int *)self_;
    int flag;
    if (self[0xe] != 0) {
        self[0xe] = 0;
        flag = 1;
    } else {
        flag = 0;
    }
    if (flag) {
        func_020346ec();
    }
    flag = is_busy();
    if (flag) {
        return;
    }
    func_ov004_021d637c(0);
    if (data_ov004_0220b2a0.unk3ccc != 0) {
        func_ov004_021c9cac(0xa);
    } else {
        func_ov004_021c9cac(0xb);
    }
    func_02031cb8((Obj02031d0c *)self);
}
