#include "ov004_wifi.h"

typedef void (*Ov004Callback)(int code, void *arg);

extern char data_ov004_0220b3f0[];

void func_ov004_021fc544(Callback *result)
{
    if (result->errcode != 0) {
        func_ov004_021fcc10(result->errcode);
        func_ov004_021fbaa4();
        return;
    }
    if (func_ov004_021fc510() != 0) {
        return;
    }
    if (data_ov004_02293c64 != 0) {
        data_ov004_02293c64(0x8000000, data_ov004_0220b3f0);
    }
    func_ov004_021fbaa4();
}
