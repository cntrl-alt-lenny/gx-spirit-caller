#include "ov004_wifi.h"

int func_ov004_021fbda8(void) {
    int result;

    func_ov004_021fcc30(3);
    result = WM_Initialize(data_ov004_02293c68->wmBuffer, func_ov004_021fbd48, 2);
    if (result == 2) {
        return 1;
    }
    func_ov004_021fcc10(result);
    func_ov004_021fcc30(0xa);
    return 0;
}
