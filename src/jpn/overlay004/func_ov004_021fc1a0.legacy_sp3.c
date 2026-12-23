#include "ov004_wifi.h"

void func_ov004_021fc1a0(Callback *result)
{
    if (result->errcode != 0) {
        func_ov004_021fc9b0(result->errcode);
        func_ov004_021fb6f4();
    } else if (func_ov004_021fc15c() == 0) {
        func_ov004_021fc9d0(9);
    }
}
