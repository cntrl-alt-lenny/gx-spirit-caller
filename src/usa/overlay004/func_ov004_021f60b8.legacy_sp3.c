#include "ov004_wifi.h"

void func_ov004_021f60b8(void) {
    int state;

    func_ov004_021f7cac();
    func_ov004_021e76cc(0, &state);
    func_ov004_021f6034();
    func_ov004_021e3620(0x31, -1, 0);
    if (state != 2) {
        func_ov004_021e3c34();
    }
    if (state == 1) {
        func_ov004_021f8278();
    }
    func_ov004_021e7744(func_ov004_021f5fd8);
}
