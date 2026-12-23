#include "ov004_wifi.h"

extern int func_ov004_021df188(void);

void func_ov004_021e857c(void) {
    if (func_ov004_021df188() != 1) {
        func_02093bfc();
    }
    func_ov004_021ff92c(&data_ov004_02293b58);
}
