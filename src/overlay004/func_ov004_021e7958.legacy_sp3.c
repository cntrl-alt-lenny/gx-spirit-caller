#include "ov004_wifi.h"

extern void (*data_ov004_02293b3c)(void);

void func_ov004_021e7958(UiScreenFunc callback) {
    data_ov004_02293b3c = callback;
}
