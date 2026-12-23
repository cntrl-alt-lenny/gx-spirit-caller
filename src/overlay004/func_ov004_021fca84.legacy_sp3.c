#include "ov004_wifi.h"

void func_ov004_021fca84(Callback *result) {
    if (result->errcode != 0) {
        func_ov004_021fcc10(result->errcode);
        func_ov004_021fcc30(9);
        return;
    }
    if (func_ov004_021fca10() == 0) {
        func_ov004_021fcc30(9);
    }
}
