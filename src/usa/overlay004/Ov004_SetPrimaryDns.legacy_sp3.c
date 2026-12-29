#include "../game/ov004_profile.h"
#include "ov004_wifi.h"

void Ov004_SetPrimaryDns(const u8 *src) {
    Ov004_ParseAddress(src, gOv004_Settings->current.data.dns1);
}
