#include "ov004_wifi.h"

void func_ov004_021fc38c(Callback *arg) {
    if (arg->errcode != 0) {
        func_ov004_021fcc10(arg->errcode);
        return;
    }
    func_ov004_021fcc30(1);
}
