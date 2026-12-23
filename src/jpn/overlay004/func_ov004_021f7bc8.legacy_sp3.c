#include "ov004_wifi.h"
#include <nitro/wm_state.h>

extern const ScanParam data_ov004_02209634;

int func_ov004_021f7bc8(void) {
    AccessPointSearch *work;

    MIi_CpuClear16(0, data_ov004_022939cc->found, 0x348);
    if (WM_Initialize(data_ov004_022939cc, (void (*)(Callback *))func_ov004_021f79f4, 3) != 2) {
        return 0;
    }
    do {
        WM_ReadStatus(&data_ov004_022939cc->status);
        work = data_ov004_022939cc;
    } while (work->status.state != 2);

    work->scan = data_ov004_02209634;
    work->scan.scanBuf = work->scanBuf;
    data_ov004_022939cc->scan.maxChannelTime = WM_GetDispersionScanPeriod();
    return func_ov004_021f7b88() != 0;
}
