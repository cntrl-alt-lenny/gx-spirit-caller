#include "ov004_wifi.h"

extern const char data_ov004_0220b0a4[];

void func_ov004_021f86c0(char *buffer) {
    u8 *address = data_ov004_02293c30->current.data.dns2;
    OS_SPrintf(buffer, data_ov004_0220b0a4, address[0], address[1], address[2], address[3]);
}
