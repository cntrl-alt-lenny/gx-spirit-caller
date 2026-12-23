#include "ov004_wifi.h"

void func_ov004_021fc12c(Callback *arg) {
    if (arg->errcode != 0) {
        func_ov004_021fc9b0(arg->errcode);
        return;
    }
    func_ov004_021fc9d0(1);
}
