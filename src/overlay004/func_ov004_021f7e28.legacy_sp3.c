#include "ov004_wifi.h"

extern const ScanParam data_ov004_02209894;
extern int func_0209e788(void *status);
extern u16 func_0209e308(void);

int func_ov004_021f7e28(void) {
    AccessPointSearch *work;

    func_0209448c(0, data_ov004_02293c2c->found, 0x348);
    if (func_0209f070(data_ov004_02293c2c, (void (*)(Callback *))func_ov004_021f7c54, 3) != 2) {
        return 0;
    }
    do {
        func_0209e788(&data_ov004_02293c2c->status);
        work = data_ov004_02293c2c;
    } while (work->status.state != 2);

    work->scan = data_ov004_02209894;
    work->scan.scanBuf = work->scanBuf;
    data_ov004_02293c2c->scan.maxChannelTime = func_0209e308();
    return func_ov004_021f7de8() != 0;
}
