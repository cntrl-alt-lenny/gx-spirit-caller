#include "ov004_wifi.h"

typedef void (*Handler)(void *arg);

typedef struct {
    Handler fn[5];
} HandlerTable;

extern HandlerTable data_ov004_022095a4;

void func_ov004_021eeed8(void) {
    HandlerTable table = data_ov004_022095a4;
    int index;

    if (func_ov004_021fa81c() != 0) {
        return;
    }
    if (data_ov004_02293bbc->outcome == 0) {
        data_ov004_02293bbc->cursor->attr01 &= ~UI_OAM_MODE_MASK;
        func_ov004_021e7958(func_ov004_021ef714);
        return;
    }
    func_ov004_021e78e0(&index, 0);
    table.fn[index](data_ov004_02293bbc->digits);
    func_ov004_021e7958(func_ov004_021ef138);
}
