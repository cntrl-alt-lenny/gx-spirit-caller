#include "ov004_wifi.h"
#include <nitro/wm_state.h>

extern const ScanParam data_ov004_02209894;

int func_ov004_021f7e28(void) {
    AccessPointSearch *work;

    MIi_CpuClear16(0, data_ov004_02293c2c->found, 0x348);
    if (WM_Initialize(data_ov004_02293c2c, (void (*)(Callback *))func_ov004_021f7c54, 3) != 2) {
        return 0;
    }
    do {
        WM_ReadStatus(&data_ov004_02293c2c->status);
        work = data_ov004_02293c2c;
    } while (work->status.state != 2);

    work->scan = data_ov004_02209894;
    work->scan.scanBuf = work->scanBuf;
    data_ov004_02293c2c->scan.maxChannelTime = WM_GetDispersionScanPeriod();
    return func_ov004_021f7de8() != 0;
}
