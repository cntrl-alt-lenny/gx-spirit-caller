#include "ov004_wifi.h"

extern int func_0209e7dc(void *arg);

void func_ov004_021fbae8(Callback *result)
{
    int error;

    if (result->errcode != 0) {
        func_ov004_021fc9b0(result->errcode);
        func_ov004_021fc9d0(0xa);
        return;
    }
    error = func_0209e7dc(func_ov004_021fbba0);
    if (error != 0) {
        func_ov004_021fc9b0(error);
        func_ov004_021fc9d0(0xa);
        return;
    }
    func_ov004_021fc9d0(1);
}
