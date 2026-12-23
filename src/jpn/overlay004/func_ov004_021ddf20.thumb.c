#pragma thumb on
#include "ov004_aoss.h"
/* Checks the parameters, then runs the whole set-up. */
int func_ov004_021ddf20(AossParams *params) {
    int result;
    if (params->scanCount == 0 || params->scanCount < -1 || params->scanInterval < -1
        || params->retryCount == 0 || params->retryCount < -1 || params->retryInterval < -1
        || params->timeout < -1 || params->user.nameLength == 0 || params->user.nameLength > 0x100
        || params->user.name[params->user.nameLength - 1] != 0)
        result = -1;
    else
        result = 0;
    if (data_ov004_02292170 == 0 || data_ov004_0229217c == 0) result = -1;
    if (result == -1) {
        params->result = 15;
        func_ov004_021dd3dc();
        return -1;
    }
    data_ov004_022913b8 = func_ov004_021de03c(sizeof(AossPacket));
    if (data_ov004_022913b8 == 0) {
        params->result = 15;
        func_ov004_021dd3dc();
        return -1;
    }
    func_ov004_021dcff8(-1);
    result = func_ov004_021dd434(params);
    func_ov004_021de028(data_ov004_022913b8);
    func_ov004_021dd3dc();
    if (data_ov004_0220a034 != -1) func_ov004_021dbba8(data_ov004_0220a034);
    return result;
}
