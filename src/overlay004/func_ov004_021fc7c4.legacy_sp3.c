#include "ov004_wifi.h"

int func_ov004_021fc7c4(void) {
    int result;

    if ((u32)(data_ov004_02293c68->state - 4) <= 2) {
        return 1;
    }
    func_ov004_021fcc30(4);
    result = func_0209f404(func_ov004_021fc668, data_ov004_02293c68->recvBuffer,
                           (unsigned short)data_ov004_02293c68->recvBufferSize, data_ov004_02293c68->sendBuffer,
                           data_ov004_02293c68->sendBufferSize, 1);
    if (result == 2) {
        return 1;
    }
    func_ov004_021fcc10(result);
    return 0;
}
