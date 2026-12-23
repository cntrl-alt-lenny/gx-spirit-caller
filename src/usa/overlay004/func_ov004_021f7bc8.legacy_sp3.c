#include "ov004_wifi.h"

extern const ScanParam data_ov004_02209634;
extern int func_0209e694(void *status);
extern u16 func_0209e214(void);

int func_ov004_021f7bc8(void) {
    AccessPointSearch *work;

    func_02094398(0, data_ov004_022939cc->found, 0x348);
    if (func_0209ef7c(data_ov004_022939cc, (void (*)(Callback *))func_ov004_021f79f4, 3) != 2) {
        return 0;
    }
    do {
        func_0209e694(&data_ov004_022939cc->status);
        work = data_ov004_022939cc;
    } while (work->status.state != 2);

    work->scan = data_ov004_02209634;
    work->scan.scanBuf = work->scanBuf;
    data_ov004_022939cc->scan.maxChannelTime = func_0209e214();
    return func_ov004_021f7b88() != 0;
}
