#include "ov004_wifi.h"

extern const char data_ov004_0220ae44[];

void func_ov004_021f84f8(char *dst)
{
    unsigned char *ip = data_ov004_022939d0->current.data.gateway;

    OS_SPrintf(dst, data_ov004_0220ae44, ip[0], ip[1], ip[2], ip[3]);
}
