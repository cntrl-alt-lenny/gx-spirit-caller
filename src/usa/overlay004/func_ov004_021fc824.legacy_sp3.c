#include "ov004_wifi.h"

void func_ov004_021fc824(Callback *result) {
    if (result->errcode != 0) {
        func_ov004_021fc9b0(result->errcode);
        func_ov004_021fc9d0(9);
        return;
    }
    if (func_ov004_021fc7b0() == 0) {
        func_ov004_021fc9d0(9);
    }
}
