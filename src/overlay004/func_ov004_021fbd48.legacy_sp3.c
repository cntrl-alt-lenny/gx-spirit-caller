#include "ov004_wifi.h"

extern void *func_0209e8d0(void *arg);

void func_ov004_021fbd48(Callback *result)
{
    int error;

    if (result->errcode != 0) {
        func_ov004_021fcc10(result->errcode);
        func_ov004_021fcc30(0xa);
        return;
    }
    error = (int)func_0209e8d0(func_ov004_021fbe00);
    if (error != 0) {
        func_ov004_021fcc10(error);
        func_ov004_021fcc30(0xa);
        return;
    }
    func_ov004_021fcc30(1);
}
