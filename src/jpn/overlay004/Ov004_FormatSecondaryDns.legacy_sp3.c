#include "../game/ov004_profile.h"
#include "ov004_wifi.h"

extern char gOv004_AddressDigitsFormat[];

void Ov004_FormatSecondaryDns(char *buffer) {
    u8 *address = gOv004_Settings->current.data.dns2;
    OS_SPrintf(buffer, gOv004_AddressDigitsFormat, address[0], address[1], address[2], address[3]);
}
