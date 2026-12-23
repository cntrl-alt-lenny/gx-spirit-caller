#include "ov004_wifi.h"

int func_ov004_021fc384(void) {
    int result;

    result = WM_EndKeySharing(&data_ov004_02293a08->keySharing);
    if (result == 2) {
        return 1;
    }
    func_ov004_021fc9b0(result);
    return 0;
}
