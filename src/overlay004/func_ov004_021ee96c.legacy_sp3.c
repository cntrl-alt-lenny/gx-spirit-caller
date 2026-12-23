#include "ov004_wifi.h"

void func_ov004_021ee96c(void) {
    if (func_ov004_021fed24(1) != 0) {
        return;
    }
    if (func_ov004_021fed24(0) != 0) {
        return;
    }
    func_ov004_021e5bf8();
    func_ov004_021f8be8(0x14);
    if (data_ov004_02293bb8->length == 0) {
        func_ov004_021e5b94(0);
    }
    if (data_ov004_02293bb8->length == 0x20) {
        func_ov004_021e5b80(0);
    }
    func_ov004_021e7958(func_ov004_021ee940);
}
