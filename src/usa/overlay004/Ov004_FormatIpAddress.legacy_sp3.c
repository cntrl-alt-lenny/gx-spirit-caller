#include "../game/ov004_profile.h"
#include "ov004_wifi.h"

extern char gOv004_AddressDigitsFormat[];

void Ov004_FormatIpAddress(char *dst) {
    u8 *ip = gOv004_Settings->current.data.address;

    OS_SPrintf(dst, gOv004_AddressDigitsFormat, ip[0], ip[1], ip[2], ip[3]);
}
