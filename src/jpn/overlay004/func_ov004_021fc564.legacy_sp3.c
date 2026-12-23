#include "ov004_wifi.h"

int func_ov004_021fc564(void) {
    int result;

    if ((u32)(data_ov004_02293a08->state - 4) <= 2) {
        return 1;
    }
    func_ov004_021fc9d0(4);
    result = func_0209f310(func_ov004_021fc408, data_ov004_02293a08->recvBuffer,
                           (unsigned short)data_ov004_02293a08->recvBufferSize, data_ov004_02293a08->sendBuffer,
                           data_ov004_02293a08->sendBufferSize, 1);
    if (result == 2) {
        return 1;
    }
    func_ov004_021fc9b0(result);
    return 0;
}
