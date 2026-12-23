#include "ov004_wifi.h"

int func_ov004_021fbe2c(void)
{
    data_ov004_02293c68->recvBufferSize = 0;
    data_ov004_02293c68->sendBufferSize = 0;
    data_ov004_02293c68->reserved48 = 0;
    data_ov004_02293c68->reserved50 = 0;
    data_ov004_02293c68->connectedAids = 1;
    data_ov004_02293c68->error = 0;
    data_ov004_02293c68->parentParam.userGameInfo = 0;
    data_ov004_02293c68->parentParam.userGameInfoLength = 0;
    data_ov004_02293c68->acceptChild = 0;
    return func_ov004_021fbda8() != 0;
}
