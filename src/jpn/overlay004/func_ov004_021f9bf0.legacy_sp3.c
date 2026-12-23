#include "ov004_wifi.h"

extern int WM_StartScanEx(void (*callback)(Callback *), ScanParam *param);

/* Starts to scan; FALSE if the driver refused. */
BOOL func_ov004_021f9bf0(void) {
    return WM_StartScanEx(func_ov004_021f9a34, &data_ov004_022939e0->scan) == WM_RESULT_OPERATING;
}
