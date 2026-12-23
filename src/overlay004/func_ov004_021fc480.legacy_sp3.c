#include "ov004_wifi.h"

int func_ov004_021fc480(void) {
    int result;

    if (data_ov004_02293c68->state != 6) {
        return 0;
    }
    func_ov004_021fcc30(3);
    result = WM_EndKeySharing(&data_ov004_02293c68->keySharing);
    if (result == 2) {
        return 1;
    }
    func_ov004_021fcc10(result);
    return 0;
}
