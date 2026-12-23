#include "ov004_wifi.h"

extern int func_0209e4f8(void);

void func_ov004_021f7f0c(void) {
    if (data_ov004_02293c2c == 0) {
        return;
    }
    while (func_0209e4f8() != 0x8000) {
    }
    func_ov004_021ff92c(&data_ov004_02293c2c);
}
