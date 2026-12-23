#include "ov004_wifi.h"

extern void (*data_ov004_022938dc)(void);

void func_ov004_021e7744(UiScreenFunc callback) {
    data_ov004_022938dc = callback;
}
