#include "ov004_wifi.h"

int func_ov004_021fbb48(void) {
    int result;

    func_ov004_021fc9d0(3);
    result = func_0209ef7c(data_ov004_02293a08->wmBuffer, func_ov004_021fbae8, 2);
    if (result == 2) {
        return 1;
    }
    func_ov004_021fc9b0(result);
    func_ov004_021fc9d0(0xa);
    return 0;
}
