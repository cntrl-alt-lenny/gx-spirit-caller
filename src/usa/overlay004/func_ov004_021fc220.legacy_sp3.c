#include "ov004_wifi.h"

int func_ov004_021fc220(void) {
    int result;

    if (data_ov004_02293a08->state != 6) {
        return 0;
    }
    func_ov004_021fc9d0(3);
    result = WM_EndKeySharing(&data_ov004_02293a08->keySharing);
    if (result == 2) {
        return 1;
    }
    func_ov004_021fc9b0(result);
    return 0;
}
