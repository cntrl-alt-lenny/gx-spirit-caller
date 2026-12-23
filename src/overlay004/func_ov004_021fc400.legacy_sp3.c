#include "ov004_wifi.h"

void func_ov004_021fc400(Callback *result)
{
    if (result->errcode != 0) {
        func_ov004_021fcc10(result->errcode);
        func_ov004_021fb954();
    } else if (func_ov004_021fc3bc() == 0) {
        func_ov004_021fcc30(9);
    }
}
