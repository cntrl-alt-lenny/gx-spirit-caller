#include "ov004_wifi.h"

void func_ov004_021fc8dc(Callback *args) {
    if (args->errcode != 0) {
        func_ov004_021fc9b0(args->errcode);
        func_ov004_021fc9d0(9);
        return;
    }
    if (data_ov004_02293a08->callback != 0) {
        if (func_ov004_021fc86c() == 0) {
            func_ov004_021fc9d0(9);
        }
        return;
    }
    if (func_ov004_021fc7b0() == 0) {
        func_ov004_021fc9d0(9);
    }
}
