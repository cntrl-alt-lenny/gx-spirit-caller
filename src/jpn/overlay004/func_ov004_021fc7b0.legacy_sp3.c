#include "ov004_wifi.h"

int func_ov004_021fc7b0(void) {
    int result;

    if ((unsigned int)(data_ov004_02293a08->state - 4) <= 2) {
        return 1;
    }
    result = WM_StartParent(func_ov004_021fc604);
    if (result != 2) {
        func_ov004_021fc9b0(result);
        return 0;
    }
    data_ov004_02293a08->reserved50 = 0;
    data_ov004_02293a08->connectedAids = 1;
    return 1;
}
