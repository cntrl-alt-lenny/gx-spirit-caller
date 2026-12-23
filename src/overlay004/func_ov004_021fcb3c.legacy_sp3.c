#include "ov004_wifi.h"

void func_ov004_021fcb3c(Callback *args) {
    if (args->errcode != 0) {
        func_ov004_021fcc10(args->errcode);
        func_ov004_021fcc30(9);
        return;
    }
    if (data_ov004_02293c68->callback != 0) {
        if (func_ov004_021fcacc() == 0) {
            func_ov004_021fcc30(9);
        }
        return;
    }
    if (func_ov004_021fca10() == 0) {
        func_ov004_021fcc30(9);
    }
}
