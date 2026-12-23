#include "game/ov004_core.h"

typedef struct Obj02031d0c Obj02031d0c;
extern void func_02031d0c(Obj02031d0c *node);
extern void func_ov004_021c9d8c(int x);
extern void func_ov004_021d6468(void *node);

void func_ov004_021d55d8(Ov004State *self) {
    int flag;
    if (self->entered != 0) {
        self->entered = 0;
        flag = 1;
    } else {
        flag = 0;
    }
    if (!flag) {
        return;
    }
    func_ov004_021d6468(0);
    if (data_ov004_0220b500.selectedRow == 3) {
        func_ov004_021c9d8c(9);
    } else {
        func_ov004_021c9d8c(5);
    }
    func_02031d0c((Obj02031d0c *)self->node);
}
