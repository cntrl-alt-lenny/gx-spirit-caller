#include "ov004_wifi.h"

typedef void (*Handler)(void *arg);

typedef struct {
    Handler fn[2];
} HandlerTable;

extern HandlerTable data_ov004_02209554;

void func_ov004_021ee280(void) {
    HandlerTable table = data_ov004_02209554;
    int index;

    if (func_ov004_021fa81c() != 0) {
        return;
    }
    if (data_ov004_02293bb8->outcome == 0) {
        data_ov004_02293bb8->cursor->attr01 &= ~UI_OAM_MODE_MASK;
        func_ov004_021e7958(func_ov004_021ee96c);
        return;
    }
    func_ov004_021e78e0(&index, 0);
    table.fn[index](data_ov004_02293bb8->text);
    func_ov004_021e7958(func_ov004_021ee524);
}
