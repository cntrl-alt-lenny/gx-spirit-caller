#include "ov004_wifi.h"

extern int func_0209e404(void);

void func_ov004_021f7cac(void) {
    if (data_ov004_022939cc == 0) {
        return;
    }
    while (func_0209e404() != 0x8000) {
    }
    func_ov004_021ff6cc(&data_ov004_022939cc);
}
