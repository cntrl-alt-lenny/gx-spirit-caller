#include "ov004_wifi.h"

int func_ov004_021fcbc0(void) {
    int result;

    func_ov004_021fcc30(3);
    result = WM_SetParentParameter(func_ov004_021fcb3c, &data_ov004_02293c68->parentParam);
    if (result == 2) {
        return 1;
    }
    func_ov004_021fcc10(result);
    func_ov004_021fcc30(9);
    return 0;
}
