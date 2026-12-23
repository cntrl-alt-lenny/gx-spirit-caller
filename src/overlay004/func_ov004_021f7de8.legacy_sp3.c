#include "ov004_wifi.h"

extern int WM_StartScanEx(void (*callback)(ScanCallback *), ScanParam *msg);

int func_ov004_021f7de8(void) {
    return WM_StartScanEx(func_ov004_021f7c54, &data_ov004_02293c2c->scan) == 2;
}
