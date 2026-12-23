#include "ov004_wifi.h"

extern int func_0209ea54(void (*callback)(Callback *), ScanParam *param);

/* Starts to scan; FALSE if the driver refused. */
BOOL func_ov004_021f9bf0(void) {
    return func_0209ea54(func_ov004_021f9a34, &data_ov004_022939e0->scan) == WM_RESULT_OPERATING;
}
