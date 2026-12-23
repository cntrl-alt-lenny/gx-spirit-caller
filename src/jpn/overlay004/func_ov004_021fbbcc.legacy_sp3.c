#include "ov004_wifi.h"

int func_ov004_021fbbcc(void)
{
    data_ov004_02293a08->recvBufferSize = 0;
    data_ov004_02293a08->sendBufferSize = 0;
    data_ov004_02293a08->reserved48 = 0;
    data_ov004_02293a08->reserved50 = 0;
    data_ov004_02293a08->connectedAids = 1;
    data_ov004_02293a08->error = 0;
    data_ov004_02293a08->parentParam.userGameInfo = 0;
    data_ov004_02293a08->parentParam.userGameInfoLength = 0;
    data_ov004_02293a08->acceptChild = 0;
    return func_ov004_021fbb48() != 0;
}
