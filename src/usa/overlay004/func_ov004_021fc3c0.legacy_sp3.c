#include "ov004_wifi.h"

int func_ov004_021fc3c0(void) {
    int result;

    func_ov004_021fc9d0(6);
    result = WM_StartKeySharing(&data_ov004_02293a08->keySharing, 0xd);
    if (result == 2) {
        return 1;
    }
    func_ov004_021fc9b0(result);
    return 0;
}
