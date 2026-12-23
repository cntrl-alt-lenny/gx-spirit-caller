#include "ov004_wifi.h"

int func_ov004_021fca10(void) {
    int result;

    if ((unsigned int)(data_ov004_02293c68->state - 4) <= 2) {
        return 1;
    }
    result = WM_StartParent(func_ov004_021fc864);
    if (result != 2) {
        func_ov004_021fcc10(result);
        return 0;
    }
    data_ov004_02293c68->reserved50 = 0;
    data_ov004_02293c68->connectedAids = 1;
    return 1;
}
