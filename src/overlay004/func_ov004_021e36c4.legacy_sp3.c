#include "ov004_wifi.h"

extern void func_ov004_02200acc(void *task, TaskFunc func);
extern void func_ov004_021e32b0(void *task, void *arg);

void func_ov004_021e36c4(void) {
    data_ov004_02293ac8->unk_19 = 1;
    func_ov004_02200acc(data_ov004_02293ac8->task, func_ov004_021e32b0);
}
