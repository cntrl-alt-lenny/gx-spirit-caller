#include "ov004_wifi.h"

int Ov004_IsLidClosed(void) {
    return ((SHARED_KEYS & SHARED_KEYS_LID) >> 15) ? TRUE : FALSE;
}
