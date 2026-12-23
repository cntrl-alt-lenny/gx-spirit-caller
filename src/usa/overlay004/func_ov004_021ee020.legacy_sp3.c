#include "ov004_wifi.h"

typedef void (*Handler)(void *arg);

typedef struct {
    Handler fn[2];
} HandlerTable;

extern HandlerTable data_ov004_022092f4;

void func_ov004_021ee020(void) {
    HandlerTable table = data_ov004_022092f4;
    int index;

    if (func_ov004_021fa5bc() != 0) {
        return;
    }
    if (data_ov004_02293958->outcome == 0) {
        data_ov004_02293958->cursor->attr01 &= ~UI_OAM_MODE_MASK;
        func_ov004_021e7744(func_ov004_021ee70c);
        return;
    }
    func_ov004_021e76cc(&index, 0);
    table.fn[index](data_ov004_02293958->text);
    func_ov004_021e7744(func_ov004_021ee2c4);
}
