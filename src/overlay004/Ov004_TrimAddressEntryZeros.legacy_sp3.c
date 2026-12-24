#include "ov004_wifi.h"

void Ov004_TrimAddressEntryZeros(void) {
    u8 *p;
    int i;
    int j;

    for (i = 0; i < 4; i++) {
        p = &gOv004_AddressEntry->digits[i * 3];
        for (j = 0; j < 3; j++) {
            if (p[j] != '0' && p[j] != ' ' && p[j] != 0) {
                break;
            }
            p[j] = j == 2 ? '0' : ' ';
        }
    }
    Ov004_DrawAddressEntry();
}
