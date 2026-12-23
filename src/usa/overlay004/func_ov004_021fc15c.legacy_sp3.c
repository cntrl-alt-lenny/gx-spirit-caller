#include "ov004_wifi.h"

Callback;

int func_ov004_021fc15c(void) {
    int result;

    func_ov004_021fc9d0(3);
    result = WM_Disconnect(func_ov004_021fc12c, 0);
    if (result == 2) {
        return 1;
    }
    func_ov004_021fc9b0(result);
    func_ov004_021fb844();
    return 0;
}
