#include "ov004_wifi.h"

Callback;

int func_ov004_021fc3bc(void) {
    int result;

    func_ov004_021fcc30(3);
    result = WM_Disconnect(func_ov004_021fc38c, 0);
    if (result == 2) {
        return 1;
    }
    func_ov004_021fcc10(result);
    func_ov004_021fbaa4();
    return 0;
}
