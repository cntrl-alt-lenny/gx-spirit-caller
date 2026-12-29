#include "../game/ov004_strings.h"
#include "../game/ov004_profile.h"
#include "ov004_wifi.h"

static inline void Format(char *dst, const u8 *a) {
    OS_SPrintf(dst, gOv004_AddressDigitsFormat, a[0], a[1], a[2], a[3]);
}

void Ov004_FormatSubnetMask(char *dst) {
    Format(dst, gOv004_Settings->current.subnetMask);
}
