#include "ov004_wifi.h"

typedef void (*Ov004Callback)(int code, void *arg);

extern char data_ov004_0220b190[];

void func_ov004_021fc2e4(Callback *result)
{
    if (result->errcode != 0) {
        func_ov004_021fc9b0(result->errcode);
        func_ov004_021fb844();
        return;
    }
    if (func_ov004_021fc2b0() != 0) {
        return;
    }
    if (data_ov004_02293a04 != 0) {
        data_ov004_02293a04(0x8000000, data_ov004_0220b190);
    }
    func_ov004_021fb844();
}
