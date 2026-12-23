#include "ov004_wifi.h"

void func_ov004_021f4a40(void) {
    if (func_ov004_021fed24(1) != 0) {
        return;
    }
    if (data_ov004_02293bf4->outcome == 1) {
        if (data_ov004_02293bf0 == 3 || func_ov004_021f8b00()->data.status != 0xff) {
            func_ov004_021e36c4();
        }
    }
    func_ov004_021fec44(3, 1, 1, 8);
    func_ov004_021fec44(3, 0, 0x14, 8);
    func_ov004_021e7958(func_ov004_021f4880);
}
