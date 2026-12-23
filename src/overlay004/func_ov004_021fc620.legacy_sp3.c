#include "ov004_wifi.h"

int func_ov004_021fc620(void) {
    int result;

    func_ov004_021fcc30(6);
    result = WM_StartKeySharing(&data_ov004_02293c68->keySharing, 0xd);
    if (result == 2) {
        return 1;
    }
    func_ov004_021fcc10(result);
    return 0;
}
