#include "ov004_wifi.h"

extern int WM_StartScanEx(void (*callback)(Callback *), ScanParam *param);

/* Starts to scan; FALSE if the driver refused. */
BOOL func_ov004_021f9e50(void) {
    return WM_StartScanEx(func_ov004_021f9c94, &data_ov004_02293c40->scan) == WM_RESULT_OPERATING;
}
