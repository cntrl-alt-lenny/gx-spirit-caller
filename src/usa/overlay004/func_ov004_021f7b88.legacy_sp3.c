#include "ov004_wifi.h"

extern int WM_StartScanEx(void (*callback)(ScanCallback *), ScanParam *msg);

int func_ov004_021f7b88(void) {
    return WM_StartScanEx(func_ov004_021f79f4, &data_ov004_022939cc->scan) == 2;
}
