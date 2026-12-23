#include "ov004_wifi.h"

typedef void (*Handler)(void *arg);

typedef struct {
    Handler fn[5];
} HandlerTable;

extern HandlerTable data_ov004_02209344;

void func_ov004_021eec78(void) {
    HandlerTable table = data_ov004_02209344;
    int index;

    if (func_ov004_021fa5bc() != 0) {
        return;
    }
    if (data_ov004_0229395c->outcome == 0) {
        data_ov004_0229395c->cursor->attr01 &= ~UI_OAM_MODE_MASK;
        func_ov004_021e7744(func_ov004_021ef4b4);
        return;
    }
    func_ov004_021e76cc(&index, 0);
    table.fn[index](data_ov004_0229395c->digits);
    func_ov004_021e7744(func_ov004_021eeed8);
}
