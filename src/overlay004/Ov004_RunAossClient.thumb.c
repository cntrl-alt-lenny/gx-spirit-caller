#pragma thumb on
#include "ov004_aoss.h"

/* Checks the parameters, then runs the whole set-up. */
int Ov004_RunAossClient(AossParams *params) {
    int result;

    if (params->scanCount == 0 || params->scanCount < -1 || params->scanInterval < -1 ||
        params->retryCount == 0 || params->retryCount < -1 || params->retryInterval < -1 ||
            params->timeout < -1 || params->user.nameLength == 0 ||
                params->user.nameLength > 0x100 || params->user.name[params->user.nameLength -
                                                                     1] != 0) {
        result = -1;
    } else {
        result = 0;
    }
    if (gOv004_AossMallocFunc == 0 || gOv004_AossFreeFunc == 0) {
        result = -1;
    }
    if (result == -1) {
        params->result = AOSS_RESULT_FAILED;
        Ov004_FreeAossScans();
        return -1;
    }
    gOv004_AossPacket = Ov004_AossMalloc(sizeof(AossPacket));
    if (gOv004_AossPacket == 0) {
        params->result = AOSS_RESULT_FAILED;
        Ov004_FreeAossScans();
        return -1;
    }
    Ov004_ReportAossStep(-1);
    result = Ov004_RunAossSession(params);
    Ov004_AossFree(gOv004_AossPacket);
    Ov004_FreeAossScans();
    if (gOv004_AossSocket != -1) {
        Ov004_AossCloseSocket(gOv004_AossSocket);
    }
    return result;
}
