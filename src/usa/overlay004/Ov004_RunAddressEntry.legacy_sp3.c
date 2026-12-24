#include "ov004_wifi.h"

void Ov004_RunAddressEntry(void) {
    Ov004_ReadAddressEntryInput();
    Ov004_UpdateAddressEntry();
}
