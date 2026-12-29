#include "../game/ov004_profile.h"
#include "ov004_wifi.h"

void Ov004_SetSecondaryDns(const u8 *src) {
    Ov004_ParseAddress(src, gOv004_Settings->current.data.dns2);
}
