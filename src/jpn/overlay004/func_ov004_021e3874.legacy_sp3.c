#include "ov004_wifi.h"

void func_ov004_021e3874(int value) {
    int state;

    func_ov004_021e7708(0, &state);
    if (state == 1) {
        func_ov004_021e34e0(value);
    }
}
