#pragma thumb on
#include "ov004_aoss.h"
/* Checks the parameters, then runs the whole set-up. */
int func_ov004_021de134(AossParams *params) {
    int result;
    if (params->scanCount == 0 || params->scanCount < -1 || params->scanInterval < -1
        || params->retryCount == 0 || params->retryCount < -1 || params->retryInterval < -1
        || params->timeout < -1 || params->user.nameLength == 0 || params->user.nameLength > 0x100
        || params->user.name[params->user.nameLength - 1] != 0)
        result = -1;
    else
        result = 0;
    if (data_ov004_022923d0 == 0 || data_ov004_022923dc == 0) result = -1;
    if (result == -1) {
        params->result = 15;
        func_ov004_021dd5f0();
        return -1;
    }
    data_ov004_02291618 = func_ov004_021de250(sizeof(AossPacket));
    if (data_ov004_02291618 == 0) {
        params->result = 15;
        func_ov004_021dd5f0();
        return -1;
    }
    func_ov004_021dd20c(-1);
    result = func_ov004_021dd648(params);
    func_ov004_021de23c(data_ov004_02291618);
    func_ov004_021dd5f0();
    if (data_ov004_0220a294 != -1) func_ov004_021dbdbc(data_ov004_0220a294);
    return result;
}
