#include "ov004_wifi.h"

extern const char data_ov004_0220ae44[];

void func_ov004_021f8460(char *buffer) {
    u8 *address = data_ov004_022939d0->current.data.dns2;
    OS_SPrintf(buffer, data_ov004_0220ae44, address[0], address[1], address[2], address[3]);
}
