#include "ov004_wifi.h"

int func_ov004_021fc960(void) {
    int result;

    func_ov004_021fc9d0(3);
    result = WM_SetParentParameter(func_ov004_021fc8dc, &data_ov004_02293a08->parentParam);
    if (result == 2) {
        return 1;
    }
    func_ov004_021fc9b0(result);
    func_ov004_021fc9d0(9);
    return 0;
}
